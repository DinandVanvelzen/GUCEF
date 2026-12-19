/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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
#include <string.h>
#include <math.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CConversionReport.h"
#include "assetpluginUSD_CUsdImporter.h"
#include "assetpluginUSD_CUsdLayer.h"

#include "TestUsdSupport.h"
#include "TestUsdCrateWriter.h"
#include "TestUsdZipWriter.h"
#include "TestUsdImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/** The body of a triangle mesh: one face of three points in the XY plane, counter-clockwise seen from +Z */
static const char* const TriangleBody =
    "    int[] faceVertexCounts = [3]\n"
    "    int[] faceVertexIndices = [0, 1, 2]\n"
    "    point3f[] points = [(0, 0, 0), (1, 0, 0), (0, 1, 0)]\n";

/*-------------------------------------------------------------------------*/

/** A material with a UsdPreviewSurface shader of a diffuse color, as a child of the prim at 'parent' */
static CORE::CString
SimpleMaterial( const char* name, const char* parent, const char* color )
{GUCEF_TRACE;

    const CORE::CString path = CORE::CString( parent ) + "/" + name;
    return CORE::CString( "    def Material \"" ) + name + "\"\n    {\n"
           "        token outputs:surface.connect = <" + path + "/S.outputs:surface>\n"
           "        def Shader \"S\"\n        {\n"
           "            uniform token info:id = \"UsdPreviewSurface\"\n"
           "            color3f inputs:diffuseColor = " + color + "\n"
           "            token outputs:surface\n"
           "        }\n    }\n";
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 epsilon = 1.0e-4 )
{GUCEF_TRACE;

    return fabs( a - b ) <= epsilon;
}

/*-------------------------------------------------------------------------*/

static bool
HasFinding( const ASSETCONVERTER::CConversionReport& report, ASSETCONVERTER::TReportItemKind kind, const char* part )
{GUCEF_TRACE;

    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
        {
            const ASSETCONVERTER::CConversionReportItem& item = entries[ e ].items[ i ];
            if ( item.kind == kind && ( item.subject.HasSubstr( part ) >= 0 || item.message.HasSubstr( part ) >= 0 ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Writes the layer text to the work folder and imports it */
static bool
ImportText( CUsdImporter& importer, const char* relativePath, const CORE::CString& text, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( !WriteWorkText( relativePath, text.C_String() ) )
        return false;
    ASSETCONVERTER::CAssetPackContext context;
    return importer.Import( WorkDiskPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

static Int32
FindLight( const ASSETCONVERTER::CAssetScene& scene, const char* name )
{GUCEF_TRACE;

    for ( size_t l=0; l<scene.lights.size(); ++l )
        if ( scene.lights[ l ].name == name )
            return (Int32) l;
    return -1;
}

/*-------------------------------------------------------------------------*/

static const ASSETCONVERTER::CAssetAnimationChannel*
FindChannel( const ASSETCONVERTER::CAssetAnimation& animation, UInt32 node, ASSETCONVERTER::TAnimationPath path )
{GUCEF_TRACE;

    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Appends the text to the bytes */
static void
AppendText( TByteVector& bytes, const char* text )
{GUCEF_TRACE;

    bytes.insert( bytes.end(), text, text + strlen( text ) );
}

/*-------------------------------------------------------------------------*/

void
PerformUsdImporterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Importer" );

    GUCEF_TESTFW_TESTCASE( "Importer: name, file kinds, what it accepts and what it consumes" )
    try
    {
        CUsdImporter importer;
        ASSERT_TRUE( "usd" == importer.GetName() && importer.GetVersion() > 0 );
        ASSETCONVERTER::TAssetFileKindVector kinds;
        importer.GetFileKinds( kinds );
        ASSERT_TRUE( 4 == kinds.size() );
        UInt32 models = 0;
        for ( size_t k=0; k<kinds.size(); ++k )
            if ( ASSETCONVERTER::ASSETKIND_MODEL == kinds[ k ].kind )
                ++models;
        ASSERT_TRUE( 4 == models );

        ASSERT_TRUE( WriteWorkText( "importer/kinds/text.usd", "#usda 1.0\n" ) );
        ASSERT_TRUE( WriteWorkText( "importer/kinds/other.usd", "this is not a USD file at all\n" ) );
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( importer.CanImport( WorkDiskPath( "importer/kinds/text.usd" ), context ) );
        ASSERT_FALSE( importer.CanImport( WorkDiskPath( "importer/kinds/other.usd" ), context ) );
        ASSERT_TRUE( importer.CanImport( "a/b/c.usda", context ) && importer.CanImport( "a/b/c.usdc", context ) && importer.CanImport( "a/b/c.usdz", context ) );
        ASSERT_FALSE( importer.CanImport( "a/b/c.obj", context ) || importer.CanImport( "a/b/c.fbx", context ) );
        ASSERT_TRUE( importer.ConsumesArchive( "a/b/c.usdz", context ) );
        ASSERT_FALSE( importer.ConsumesArchive( "a/b/c.usda", context ) || importer.ConsumesArchive( "a/b/c.zip", context ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a mesh with a texture coordinate set and a UsdPreviewSurface material with a texture, below a transformed Xform" )
    try
    {
        const UInt8 pixels[ 8 ] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        ASSERT_TRUE( WriteWorkFile( "importer/mesh/textures/base.png", GUCEF::vector< UInt8 >( pixels, pixels + 8 ) ) );
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n( defaultPrim = \"Root\" metersPerUnit = 0.01 upAxis = \"Y\" )\n"
            "def Xform \"Root\"\n{\n"
            "    double3 xformOp:translate = (1, 2, 3)\n"
            "    uniform token[] xformOpOrder = [\"xformOp:translate\"]\n"
            "    def Mesh \"Quad\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n    {\n"
            "        int[] faceVertexCounts = [4]\n"
            "        int[] faceVertexIndices = [0, 1, 2, 3]\n"
            "        point3f[] points = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0)]\n"
            "        normal3f[] normals = [(0, 0, 1)] ( interpolation = \"constant\" )\n"
            "        texCoord2f[] primvars:st = [(0, 0), (1, 0), (1, 1), (0, 1)] ( interpolation = \"vertex\" )\n"
            "        rel material:binding = </Root/Looks/Mat>\n    }\n"
            "    def Scope \"Looks\"\n    {\n"
            "        def Material \"Mat\"\n        {\n"
            "            token outputs:surface.connect = </Root/Looks/Mat/Surface.outputs:surface>\n"
            "            def Shader \"Surface\"\n            {\n"
            "                uniform token info:id = \"UsdPreviewSurface\"\n"
            "                color3f inputs:diffuseColor.connect = </Root/Looks/Mat/Tex.outputs:rgb>\n"
            "                float inputs:metallic = 1\n"
            "                float inputs:roughness = 0.25\n"
            "                token outputs:surface\n            }\n"
            "            def Shader \"Reader\"\n            {\n"
            "                uniform token info:id = \"UsdPrimvarReader_float2\"\n"
            "                token inputs:varname = \"st\"\n"
            "                float2 outputs:result\n            }\n"
            "            def Shader \"Tex\"\n            {\n"
            "                uniform token info:id = \"UsdUVTexture\"\n"
            "                asset inputs:file = @textures/base.png@\n"
            "                float2 inputs:st.connect = </Root/Looks/Mat/Reader.outputs:result>\n"
            "                token inputs:wrapS = \"repeat\"\n"
            "                float3 outputs:rgb\n            }\n"
            "        }\n    }\n}\n" );
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/mesh/model.usda", text, scene, report ) );

        ASSERT_TRUE( 100.0 == scene.coordinateSystem.GetUnitsPerMetre() );
        ASSERT_TRUE( MATH::SIGNEDAXIS_POSITIVE_Y == scene.coordinateSystem.GetUpAxis() && MATH::SIGNEDAXIS_NEGATIVE_Z == scene.coordinateSystem.GetForwardAxis() );
        const Int32 root = scene.FindNode( "Root" );
        const Int32 quad = scene.FindNode( "Quad" );
        ASSERT_TRUE( root >= 0 && quad >= 0 && scene.nodes[ (size_t) quad ].parent == root );
        const MATH::TFloat32Transform3D& transform = scene.nodes[ (size_t) root ].transform;
        ASSERT_TRUE( Near( transform.position.x, 1 ) && Near( transform.position.y, 2 ) && Near( transform.position.z, 3 ) );

        ASSERT_TRUE( 1 == scene.meshes.size() && 0 == scene.nodes[ (size_t) quad ].mesh );
        const ASSETCONVERTER::CAssetMesh& mesh = scene.meshes[ 0 ];
        ASSERT_TRUE( 1 == mesh.subMeshes.size() );
        const ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ 0 ];
        ASSERT_TRUE( 4 == sub.GetVertexCount() && 2 == sub.GetTriangleCount() && 12 == sub.normals.size() );
        ASSERT_TRUE( Near( sub.normals[ 2 ], 1.0 ) );
        // the second component of the texture coordinates is turned over: v = 1 - v
        ASSERT_TRUE( 8 == sub.uvSets[ 0 ].size() && Near( sub.uvSets[ 0 ][ 0 ], 0 ) && Near( sub.uvSets[ 0 ][ 1 ], 1 ) && Near( sub.uvSets[ 0 ][ 3 ], 1 ) && Near( sub.uvSets[ 0 ][ 5 ], 0 ) );

        ASSERT_TRUE( 1 == scene.materials.size() && sub.materialIndex == 0 );
        const ASSETCONVERTER::CAssetMaterial& material = scene.materials[ 0 ];
        ASSERT_TRUE( "Mat" == material.name && Near( material.metallicFactor, 1 ) && Near( material.roughnessFactor, 0.25 ) );
        ASSERT_TRUE( material.baseColorTexture.textureIndex >= 0 && 0 == material.baseColorTexture.texCoord );
        ASSERT_TRUE( scene.textures.size() >= 1 && scene.textures[ (size_t) material.baseColorTexture.textureIndex ].sources.size() >= 1 );
        ASSERT_TRUE( scene.textures[ (size_t) material.baseColorTexture.textureIndex ].sources[ 0 ].EndsWith( "textures/base.png" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: geometry subsets give one submesh per material; the material of the mesh covers the other faces" )
    try
    {
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n"
            "def Mesh \"M\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n{\n"
            "    int[] faceVertexCounts = [4, 4, 3]\n"
            "    int[] faceVertexIndices = [0, 1, 2, 3, 1, 4, 5, 2, 4, 6, 5]\n"
            "    point3f[] points = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0), (2, 0, 0), (2, 1, 0), (3, 0, 0)]\n"
            "    rel material:binding = </Mats/Red>\n"
            "    def GeomSubset \"Blue\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n    {\n"
            "        uniform token elementType = \"face\"\n"
            "        uniform token familyName = \"materialBind\"\n"
            "        int[] indices = [1]\n"
            "        rel material:binding = </Mats/Blue>\n    }\n}\n"
            "def Scope \"Mats\"\n{\n" ) + SimpleMaterial( "Red", "/Mats", "(1, 0, 0)" ) + SimpleMaterial( "Blue", "/Mats", "(0, 0, 1)" ) + "}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/subsets/model.usda", text, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 2 == scene.meshes[ 0 ].subMeshes.size() && 2 == scene.materials.size() );
        // the subset first, then the rest of the faces
        const ASSETCONVERTER::CAssetSubMesh& blue = scene.meshes[ 0 ].subMeshes[ 0 ];
        const ASSETCONVERTER::CAssetSubMesh& red = scene.meshes[ 0 ].subMeshes[ 1 ];
        ASSERT_TRUE( 2 == blue.GetTriangleCount() && 4 == blue.GetVertexCount() );
        ASSERT_TRUE( 3 == red.GetTriangleCount() && 7 == red.GetVertexCount() );
        ASSERT_TRUE( blue.materialIndex >= 0 && red.materialIndex >= 0 && blue.materialIndex != red.materialIndex );
        ASSERT_TRUE( Near( scene.materials[ (size_t) blue.materialIndex ].baseColorFactor[ 2 ], 1 ) && Near( scene.materials[ (size_t) blue.materialIndex ].baseColorFactor[ 0 ], 0 ) );
        ASSERT_TRUE( Near( scene.materials[ (size_t) red.materialIndex ].baseColorFactor[ 0 ], 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: UsdPreviewSurface: textures with wrap modes and a 2d transform, packed metallic and roughness, occlusion, emissive, opacity with a cutoff, extensions and what is not converted" )
    try
    {
        const char* const files[ 5 ] = { "albedo", "normal", "orm", "emissive", "other" };
        for ( UInt32 f=0; f<5; ++f )
            ASSERT_TRUE( WriteWorkFile( CORE::CString( "importer/materials/textures/" ) + files[ f ] + ".png", TByteVector( 8, (UInt8) ( 0x20 + f ) ) ) );
        const CORE::CString textureShader = "            uniform token info:id = \"UsdUVTexture\"\n";
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\n"
            "def Scope \"M\"\n{\n"
            "    def Material \"A\"\n    {\n"
            "        float inputs:rough = 0.7\n"
            "        token outputs:surface.connect = </M/A/S.outputs:surface>\n"
            "        def Shader \"S\"\n        {\n"
            "            uniform token info:id = \"UsdPreviewSurface\"\n"
            "            color3f inputs:diffuseColor.connect = </M/A/Albedo.outputs:rgb>\n"
            "            float inputs:opacity.connect = </M/A/Albedo.outputs:a>\n"
            "            float inputs:opacityThreshold = 0.4\n"
            "            normal3f inputs:normal.connect = </M/A/Normal.outputs:rgb>\n"
            "            float inputs:metallic.connect = </M/A/Orm.outputs:b>\n"
            "            float inputs:roughness.connect = </M/A.inputs:rough>\n"
            "            float inputs:occlusion.connect = </M/A/Orm.outputs:r>\n"
            "            color3f inputs:emissiveColor.connect = </M/A/Emissive.outputs:rgb>\n"
            "            float inputs:ior = 1.33\n"
            "            float inputs:clearcoat = 0.5\n"
            "            float inputs:clearcoatRoughness = 0.2\n"
            "            token outputs:surface\n        }\n"
            "        def Shader \"Albedo\"\n        {\n" ) + textureShader +
            "            asset inputs:file = @textures/albedo.png@\n"
            "            float2 inputs:st.connect = </M/A/Xf.outputs:result>\n"
            "            token inputs:wrapS = \"clamp\"\n            token inputs:wrapT = \"mirror\"\n"
            "            float3 outputs:rgb\n            float outputs:a\n        }\n"
            "        def Shader \"Normal\"\n        {\n" + textureShader +
            "            asset inputs:file = @textures/normal.png@\n"
            "            float4 inputs:scale = (2, 2, 2, 1)\n            float4 inputs:bias = (-1, -1, -1, 0)\n"
            "            float3 outputs:rgb\n        }\n"
            "        def Shader \"Orm\"\n        {\n" + textureShader +
            "            asset inputs:file = @textures/orm.png@\n"
            "            float outputs:r\n            float outputs:b\n        }\n"
            "        def Shader \"Emissive\"\n        {\n" + textureShader +
            "            asset inputs:file = @textures/emissive.png@\n"
            "            float4 inputs:scale = (4, 4, 4, 1)\n            float3 outputs:rgb\n        }\n"
            "        def Shader \"Xf\"\n        {\n"
            "            uniform token info:id = \"UsdTransform2d\"\n"
            "            float2 inputs:in.connect = </M/A/Reader.outputs:result>\n"
            "            float inputs:rotation = 0\n            float2 inputs:scale = (2, 3)\n            float2 inputs:translation = (0.25, 0.5)\n"
            "            float2 outputs:result\n        }\n"
            "        def Shader \"Reader\"\n        {\n"
            "            uniform token info:id = \"UsdPrimvarReader_float2\"\n"
            "            token inputs:varname = \"uv0\"\n            float2 outputs:result\n        }\n"
            "    }\n"
            "    def Material \"B\"\n    {\n"
            "        token outputs:surface.connect = </M/B/S.outputs:surface>\n"
            "        def Shader \"S\"\n        {\n"
            "            uniform token info:id = \"UsdPreviewSurface\"\n"
            "            float inputs:opacity = 0.5\n"
            "            int inputs:useSpecularWorkflow = 1\n"
            "            color3f inputs:specularColor = (1, 1, 1)\n"
            "            float inputs:displacement = 0.1\n"
            "            token outputs:surface\n        }\n    }\n"
            "    def Material \"C\"\n    {\n"
            "        token outputs:surface.connect = </M/C/S.outputs:surface>\n"
            "        def Shader \"S\"\n        {\n"
            "            uniform token info:id = \"ND_standard_surface_surfaceshader\"\n"
            "            token outputs:surface\n        }\n    }\n"
            "}\n"
            "def Mesh \"T1\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n{\n" + TriangleBody + "    rel material:binding = </M/A>\n}\n"
            "def Mesh \"T2\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n{\n" + TriangleBody + "    rel material:binding = </M/B>\n}\n"
            "def Mesh \"T3\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n{\n" + TriangleBody + "    rel material:binding = </M/C>\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/materials/model.usda", text, scene, report ) );
        ASSERT_TRUE( 3 == scene.materials.size() );

        const ASSETCONVERTER::CAssetMaterial& a = scene.materials[ 0 ];
        ASSERT_TRUE( "A" == a.name );
        ASSERT_TRUE( a.baseColorTexture.textureIndex >= 0 );
        const ASSETCONVERTER::CAssetTexture& albedo = scene.textures[ (size_t) a.baseColorTexture.textureIndex ];
        ASSERT_TRUE( IMAGE::WRAPMODE_CLAMP == albedo.wrapS && IMAGE::WRAPMODE_MIRROR == albedo.wrapT );
        // the 2d transform: scale (2, 3), translation (0.25, 0.5), v turned over
        ASSERT_TRUE( a.baseColorTexture.hasTransform && Near( a.baseColorTexture.tiling[ 0 ], 2 ) && Near( a.baseColorTexture.tiling[ 1 ], 3 ) );
        ASSERT_TRUE( Near( a.baseColorTexture.offset[ 0 ], 0.25 ) && Near( a.baseColorTexture.offset[ 1 ], 1.0 - 0.5 - 3.0 ) && 0 == a.baseColorTexture.texCoord );
        // the alpha of the base color with a cutoff
        ASSERT_TRUE( ASSETCONVERTER::ALPHAMODE_MASK == a.alphaMode && Near( a.alphaCutoff, 0.4 ) );
        ASSERT_TRUE( a.normalTexture.textureIndex >= 0 && ASSETCONVERTER::TEXTUREUSAGE_NORMAL == scene.textures[ (size_t) a.normalTexture.textureIndex ].usage );
        // the roughness is a value of the material, the metallic factor comes from a channel of a texture that is packed
        ASSERT_TRUE( Near( a.roughnessFactor, 0.7 ) && a.metallicRoughnessTexture.textureIndex >= 0 );
        ASSERT_TRUE( 1 == scene.textures[ (size_t) a.metallicRoughnessTexture.textureIndex ].operations.size() && 1 == scene.textures[ (size_t) a.metallicRoughnessTexture.textureIndex ].sources.size() );
        ASSERT_TRUE( a.occlusionTexture.textureIndex >= 0 && scene.textures[ (size_t) a.occlusionTexture.textureIndex ].sources[ 0 ].EndsWith( "orm.png" ) );
        ASSERT_TRUE( a.emissiveTexture.textureIndex >= 0 && Near( a.emissiveFactor[ 0 ], 4 ) );
        ASSERT_TRUE( GUCEF_NULL != a.extensions.FindChild( "KHR_materials_ior" ) && GUCEF_NULL != a.extensions.FindChild( "KHR_materials_clearcoat" ) );

        // an opacity value makes a blended material; the specular workflow and the displacement are reported
        const ASSETCONVERTER::CAssetMaterial& b = scene.materials[ 1 ];
        ASSERT_TRUE( ASSETCONVERTER::ALPHAMODE_BLEND == b.alphaMode && Near( b.baseColorFactor[ 3 ], 0.5 ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_APPROXIMATION, "specular workflow" ) && HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "displacement" ) );

        // a shader that is not UsdPreviewSurface keeps its name and is reported
        const ASSETCONVERTER::CAssetMaterial& c = scene.materials[ 2 ];
        ASSERT_TRUE( c.source.shaderName.HasSubstr( "ND_standard_surface_surfaceshader" ) >= 0 );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "ND_standard_surface_surfaceshader" ) || HasFinding( report, ASSETCONVERTER::REPORTITEM_APPROXIMATION, "ND_standard_surface_surfaceshader" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a mesh without normals gets smooth normals; left handed meshes are turned; a double sided mesh gets a double sided material" )
    try
    {
        const CORE::CString right = CORE::CString( "#usda 1.0\ndef Mesh \"R\"\n{\n" ) + TriangleBody + "}\n";
        const CORE::CString left = CORE::CString( "#usda 1.0\ndef Mesh \"L\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n{\n" ) + TriangleBody +
            "    uniform token orientation = \"leftHanded\"\n    uniform bool doubleSided = true\n    rel material:binding = </Mats/Grey>\n}\n"
            "def Scope \"Mats\"\n{\n" + SimpleMaterial( "Grey", "/Mats", "(0.5, 0.5, 0.5)" ) + "}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene sceneRight;
        ASSETCONVERTER::CConversionReport reportRight;
        ASSERT_TRUE( ImportText( importer, "importer/orient/right.usda", right, sceneRight, reportRight ) );
        ASSERT_TRUE( 1 == sceneRight.meshes.size() && 1 == sceneRight.meshes[ 0 ].subMeshes.size() );
        const ASSETCONVERTER::CAssetSubMesh& a = sceneRight.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 3 == a.GetVertexCount() && 9 == a.normals.size() && Near( a.normals[ 2 ], 1 ) && Near( a.normals[ 8 ], 1 ) );
        ASSERT_TRUE( 3 == a.indices.size() && 0 == a.indices[ 0 ] && 1 == a.indices[ 1 ] && 2 == a.indices[ 2 ] );
        ASSERT_TRUE( HasFinding( reportRight, ASSETCONVERTER::REPORTITEM_APPROXIMATION, "no normals" ) );

        ASSETCONVERTER::CAssetScene sceneLeft;
        ASSETCONVERTER::CConversionReport reportLeft;
        ASSERT_TRUE( ImportText( importer, "importer/orient/left.usda", left, sceneLeft, reportLeft ) );
        ASSERT_TRUE( 1 == sceneLeft.meshes.size() && 1 == sceneLeft.meshes[ 0 ].subMeshes.size() );
        const ASSETCONVERTER::CAssetSubMesh& b = sceneLeft.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 3 == b.indices.size() && 0 == b.indices[ 0 ] && 2 == b.indices[ 1 ] && 1 == b.indices[ 2 ] );
        ASSERT_TRUE( Near( b.normals[ 2 ], -1 ) );
        ASSERT_TRUE( b.materialIndex >= 0 && sceneLeft.materials[ (size_t) b.materialIndex ].doubleSided );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: primvars: indexed face varying normals split vertices, indexed and constant texture coordinate sets, display colors without a material" )
    try
    {
        const CORE::CString text = CORE::CString(
            "#usda 1.0\ndef Mesh \"M\"\n{\n"
            "    int[] faceVertexCounts = [4, 4]\n"
            "    int[] faceVertexIndices = [0, 1, 2, 3, 1, 4, 5, 2]\n"
            "    point3f[] points = [(0, 0, 0), (1, 0, 0), (1, 1, 0), (0, 1, 0), (2, 0, 0), (2, 1, 0)]\n"
            "    normal3f[] primvars:normals = [(0, 0, 1), (0, 1, 0)] ( interpolation = \"faceVarying\" )\n"
            "    int[] primvars:normals:indices = [0, 0, 0, 0, 1, 1, 1, 1]\n"
            "    texCoord2f[] primvars:st = [(0, 0), (1, 1)] ( interpolation = \"vertex\" )\n"
            "    int[] primvars:st:indices = [0, 1, 0, 1, 0, 1]\n"
            "    texCoord2f[] primvars:second = [(0.5, 0.25)] ( interpolation = \"constant\" )\n"
            "    color3f[] primvars:displayColor = [(1, 0, 0)] ( interpolation = \"constant\" )\n"
            "    float[] primvars:displayOpacity = [0.5] ( interpolation = \"constant\" )\n}\n" );
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/primvars/model.usda", text, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        const ASSETCONVERTER::CAssetSubMesh& sub = scene.meshes[ 0 ].subMeshes[ 0 ];
        // the shared points 1 and 2 have another normal on each face: they become two vertices each
        ASSERT_TRUE( 8 == sub.GetVertexCount() && 4 == sub.GetTriangleCount() );
        // the first vertex of the second face is the point 1 with the normal (0, 1, 0)
        ASSERT_TRUE( Near( sub.normals[ 4 * 3 + 1 ], 1 ) && Near( sub.normals[ 1 * 3 + 2 ], 1 ) );
        ASSERT_TRUE( 16 == sub.uvSets[ 0 ].size() && 16 == sub.uvSets[ 1 ].size() && 0 == sub.uvSets[ 2 ].size() );
        // point 1 has the second texture coordinate (1, 1), turned over (1, 0); point 0 the first (0, 0) giving (0, 1)
        ASSERT_TRUE( Near( sub.uvSets[ 0 ][ 0 ], 0 ) && Near( sub.uvSets[ 0 ][ 1 ], 1 ) && Near( sub.uvSets[ 0 ][ 2 ], 1 ) && Near( sub.uvSets[ 0 ][ 3 ], 0 ) );
        ASSERT_TRUE( Near( sub.uvSets[ 1 ][ 0 ], 0.5 ) && Near( sub.uvSets[ 1 ][ 1 ], 0.75 ) && Near( sub.uvSets[ 1 ][ 14 ], 0.5 ) );
        ASSERT_TRUE( -1 == sub.materialIndex && 32 == sub.colours.size() && sub.coloursAreBaseColour );
        ASSERT_TRUE( Near( sub.colours[ 0 ], 1 ) && Near( sub.colours[ 1 ], 0 ) && Near( sub.colours[ 3 ], 0.5 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a mesh of 22500 quads with vertex normals and texture coordinates is welded to its points" )
    try
    {
        static const UInt32 n = 150;
        TByteVector bytes;
        AppendText( bytes, "#usda 1.0\ndef Mesh \"Grid\"\n{\n    int[] faceVertexCounts = [" );
        for ( UInt32 f=0; f<n*n; ++f )
            AppendText( bytes, f > 0 ? ", 4" : "4" );
        AppendText( bytes, "]\n    int[] faceVertexIndices = [" );
        for ( UInt32 y=0; y<n; ++y )
        {
            for ( UInt32 x=0; x<n; ++x )
            {
                const UInt32 a = y * ( n + 1 ) + x;
                const CORE::CString corners = CORE::ToString( a ) + ", " + CORE::ToString( a + 1 ) + ", " + CORE::ToString( a + n + 2 ) + ", " + CORE::ToString( a + n + 1 );
                AppendText( bytes, ( ( 0 == x && 0 == y ) ? corners : ", " + corners ).C_String() );
            }
        }
        AppendText( bytes, "]\n    point3f[] points = [" );
        for ( UInt32 y=0; y<=n; ++y )
        {
            for ( UInt32 x=0; x<=n; ++x )
            {
                const CORE::CString point = "(" + CORE::ToString( x ) + ", " + CORE::ToString( y ) + ", 0)";
                AppendText( bytes, ( ( 0 == x && 0 == y ) ? point : ", " + point ).C_String() );
            }
        }
        AppendText( bytes, "]\n    normal3f[] normals = [(0, 0, 1)] ( interpolation = \"constant\" )\n    texCoord2f[] primvars:st = [" );
        for ( UInt32 y=0; y<=n; ++y )
        {
            for ( UInt32 x=0; x<=n; ++x )
            {
                const CORE::CString uv = "(" + CORE::ToString( (Float32) x / n ) + ", " + CORE::ToString( (Float32) y / n ) + ")";
                AppendText( bytes, ( ( 0 == x && 0 == y ) ? uv : ", " + uv ).C_String() );
            }
        }
        AppendText( bytes, "] ( interpolation = \"vertex\" )\n}\n" );
        ASSERT_TRUE( WriteWorkFile( "importer/grid/model.usda", bytes ) );
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( importer.Import( WorkDiskPath( "importer/grid/model.usda" ), context, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( ( n + 1 ) * ( n + 1 ) == scene.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() && 2 * n * n == scene.meshes[ 0 ].subMeshes[ 0 ].GetTriangleCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a usdz package with a Fab shaped layer: the textures are read from the package" )
    try
    {
        const CORE::CString layer = CORE::CString(
            "#usda 1.0\n( defaultPrim = \"Asset\" metersPerUnit = 0.01 upAxis = \"Y\" )\n"
            "def Xform \"Asset\" ( kind = \"component\" )\n{\n"
            "    def Mesh \"Body\" ( prepend apiSchemas = [\"MaterialBindingAPI\"] )\n    {\n" ) + TriangleBody +
            "        texCoord2f[] primvars:st0 = [(0, 0), (1, 0), (0, 1)] ( interpolation = \"vertex\" )\n"
            "        rel material:binding = </Asset/Looks/Skin>\n    }\n"
            "    def Scope \"Looks\"\n    {\n"
            "        def Material \"Skin\"\n        {\n"
            "            token outputs:surface.connect = </Asset/Looks/Skin/Pbr.outputs:surface>\n"
            "            def Shader \"Pbr\"\n            {\n"
            "                uniform token info:id = \"UsdPreviewSurface\"\n"
            "                color3f inputs:diffuseColor.connect = </Asset/Looks/Skin/Albedo.outputs:rgb>\n"
            "                token outputs:surface\n            }\n"
            "            def Shader \"Uv\"\n            {\n"
            "                uniform token info:id = \"UsdPrimvarReader_float2\"\n"
            "                token inputs:varname = \"st0\"\n"
            "                float2 outputs:result\n            }\n"
            "            def Shader \"Albedo\"\n            {\n"
            "                uniform token info:id = \"UsdUVTexture\"\n"
            "                asset inputs:file = @textures/albedo.png@\n"
            "                float2 inputs:st.connect = </Asset/Looks/Skin/Uv.outputs:result>\n"
            "                float3 outputs:rgb\n            }\n"
            "        }\n    }\n}\n";
        GUCEF::vector< CORE::CString > names;
        GUCEF::vector< TByteVector > contents;
        names.push_back( "scene.usda" );
        contents.push_back( TByteVector( layer.C_String(), layer.C_String() + strlen( layer.C_String() ) ) );
        names.push_back( "textures/albedo.png" );
        contents.push_back( TByteVector( 8, 0x42 ) );
        TByteVector zip;
        BuildStoredZip( names, contents, true, zip );
        ASSERT_TRUE( WriteWorkFile( "importer/pack/asset.usdz", zip ) );

        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( importer.Import( WorkDiskPath( "importer/pack/asset.usdz" ), context, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.materials.size() && scene.textures.size() >= 1 );
        const ASSETCONVERTER::CAssetSubMesh& sub = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 3 == sub.GetVertexCount() && 6 == sub.uvSets[ 0 ].size() );
        const CORE::CString source = scene.textures[ 0 ].sources[ 0 ];
        ASSERT_TRUE( source.EndsWith( "textures/albedo.png" ) );
        // the file stays readable while the importer is alive
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( content, source ) && 8 == content.GetDataSize() );
        ASSERT_TRUE( scene.dependencies.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: metres per unit and the up axis become the coordinate system; cameras and lights of a Z up stage get an aim node" )
    try
    {
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene centimetres;
        ASSETCONVERTER::CConversionReport report1;
        ASSERT_TRUE( ImportText( importer, "importer/units/cm.usda", "#usda 1.0\n( metersPerUnit = 0.01 upAxis = \"Y\" )\ndef Xform \"A\" {}\n", centimetres, report1 ) );
        ASSERT_TRUE( Near( centimetres.coordinateSystem.GetUnitsPerMetre(), 100 ) && MATH::SIGNEDAXIS_POSITIVE_Y == centimetres.coordinateSystem.GetUpAxis() );
        ASSETCONVERTER::CAssetScene metres;
        ASSETCONVERTER::CConversionReport report2;
        ASSERT_TRUE( ImportText( importer, "importer/units/m.usda", "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\ndef Xform \"A\" {}\n", metres, report2 ) );
        ASSERT_TRUE( Near( metres.coordinateSystem.GetUnitsPerMetre(), 1 ) );
        ASSETCONVERTER::CAssetScene zUp;
        ASSETCONVERTER::CConversionReport report3;
        ASSERT_TRUE( ImportText( importer, "importer/units/z.usda",
            "#usda 1.0\n( metersPerUnit = 0.001 upAxis = \"Z\" )\ndef Xform \"A\"\n{\n    def Camera \"Cam\" {}\n    def DistantLight \"Sun\" {}\n}\n", zUp, report3 ) );
        ASSERT_TRUE( Near( zUp.coordinateSystem.GetUnitsPerMetre(), 1000 ) );
        ASSERT_TRUE( MATH::SIGNEDAXIS_POSITIVE_Z == zUp.coordinateSystem.GetUpAxis() && MATH::SIGNEDAXIS_POSITIVE_Y == zUp.coordinateSystem.GetForwardAxis() );
        ASSERT_TRUE( MATH::CCoordinateSystem::GetAxisName( MATH::SIGNEDAXIS_POSITIVE_X ) == CORE::CString( "+X" ) && MATH::SIGNEDAXIS_POSITIVE_X == zUp.coordinateSystem.GetRightAxis() );
        const Int32 aim = zUp.FindNode( "Cam_aim" );
        ASSERT_TRUE( aim >= 0 && zUp.nodes[ (size_t) aim ].camera >= 0 && zUp.nodes[ (size_t) aim ].parent == zUp.FindNode( "Cam" ) );
        // a turn of -90 degrees about X
        ASSERT_TRUE( Near( zUp.nodes[ (size_t) aim ].transform.rotation.x, -0.70710678 ) && Near( zUp.nodes[ (size_t) aim ].transform.rotation.w, 0.70710678 ) );
        const Int32 sun = zUp.FindNode( "Sun_aim" );
        ASSERT_TRUE( sun >= 0 && zUp.nodes[ (size_t) sun ].light >= 0 );
        ASSERT_TRUE( centimetres.FindNode( "Cam_aim" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: cameras: perspective from the focal length and the apertures, orthographic from the aperture" )
    try
    {
        const CORE::CString text =
            "#usda 1.0\n( metersPerUnit = 0.01 upAxis = \"Y\" )\n"
            "def Camera \"Persp\"\n{\n"
            "    float focalLength = 35\n    float horizontalAperture = 36\n    float verticalAperture = 24\n"
            "    float2 clippingRange = (0.1, 500)\n    float fStop = 2.8\n    float focusDistance = 400\n}\n"
            "def Camera \"Ortho\"\n{\n    token projection = \"orthographic\"\n    float horizontalAperture = 200\n    float verticalAperture = 100\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/cameras/model.usda", text, scene, report ) );
        ASSERT_TRUE( 2 == scene.cameras.size() );
        const ASSETCONVERTER::CAssetCamera& persp = scene.cameras[ 0 ];
        ASSERT_TRUE( ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE == persp.projection && "Persp" == persp.name );
        ASSERT_TRUE( Near( persp.horizontalFov, 2.0 * atan( 36.0 / ( 2.0 * 35.0 ) ), 1.0e-4 ) );
        ASSERT_TRUE( Near( persp.aspectRatio, 1.5 ) && Near( persp.nearClip, 0.1 ) && Near( persp.farClip, 500 ) );
        // the apertures are in tenths of a scene unit: a centimetre scene gives millimetres
        ASSERT_TRUE( Near( persp.focalLength, 35 ) && Near( persp.sensorWidth, 36 ) && Near( persp.sensorHeight, 24 ) );
        ASSERT_TRUE( Near( persp.aperture, 2.8 ) && Near( persp.focusDistance, 400 ) );
        const ASSETCONVERTER::CAssetCamera& ortho = scene.cameras[ 1 ];
        ASSERT_TRUE( ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC == ortho.projection && Near( ortho.orthoWidth, 20 ) );
        ASSERT_TRUE( scene.nodes[ (size_t) scene.FindNode( "Persp" ) ].camera == 0 && scene.nodes[ (size_t) scene.FindNode( "Ortho" ) ].camera == 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: lights: intensity and exposure, colour, the shaping cone, the shapes, old style inputs and the dome light" )
    try
    {
        ASSERT_TRUE( WriteWorkFile( "importer/lights/sky.hdr", TByteVector( 16, 0x11 ) ) );
        const CORE::CString text =
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\n"
            "def SphereLight \"Bulb\"\n{\n    float inputs:intensity = 3\n    float inputs:exposure = 1\n    color3f inputs:color = (1, 0.5, 0.25)\n    float inputs:radius = 0.2\n}\n"
            "def SphereLight \"Spot\" ( prepend apiSchemas = [\"ShapingAPI\"] )\n{\n    float inputs:shaping:cone:angle = 30\n    float inputs:shaping:cone:softness = 0.5\n}\n"
            "def RectLight \"Panel\"\n{\n    float width = 2\n    float height = 3\n    float intensity = 5\n}\n"
            "def DistantLight \"Sun\"\n{\n    float inputs:intensity = 4\n}\n"
            "def DiskLight \"Disc\"\n{\n    float inputs:radius = 1\n}\n"
            "def CylinderLight \"Tube\"\n{\n    float inputs:length = 2\n    float inputs:radius = 0.1\n}\n"
            "def DomeLight \"Sky\"\n{\n    asset inputs:texture:file = @sky.hdr@\n    float inputs:intensity = 2\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/lights/model.usda", text, scene, report ) );
        ASSERT_TRUE( 6 == scene.lights.size() );

        const Int32 bulb = FindLight( scene, "Bulb" );
        ASSERT_TRUE( bulb >= 0 );
        ASSERT_TRUE( ASSETCONVERTER::LIGHTTYPE_POINT == scene.lights[ (size_t) bulb ].type && Near( scene.lights[ (size_t) bulb ].intensity, 6 ) );
        ASSERT_TRUE( Near( scene.lights[ (size_t) bulb ].colour[ 0 ], 1 ) && Near( scene.lights[ (size_t) bulb ].colour[ 1 ], 0.5 ) && Near( scene.lights[ (size_t) bulb ].colour[ 2 ], 0.25 ) );
        ASSERT_TRUE( Near( scene.lights[ (size_t) bulb ].sourceRadius, 0.2 ) );

        const Int32 spot = FindLight( scene, "Spot" );
        ASSERT_TRUE( spot >= 0 && ASSETCONVERTER::LIGHTTYPE_SPOT == scene.lights[ (size_t) spot ].type );
        ASSERT_TRUE( Near( scene.lights[ (size_t) spot ].outerConeAngle, 30.0 * 3.14159265358979 / 180.0 ) && Near( scene.lights[ (size_t) spot ].innerConeAngle, 15.0 * 3.14159265358979 / 180.0 ) );

        const Int32 panel = FindLight( scene, "Panel" );
        ASSERT_TRUE( panel >= 0 && ASSETCONVERTER::LIGHTTYPE_RECT == scene.lights[ (size_t) panel ].type );
        ASSERT_TRUE( Near( scene.lights[ (size_t) panel ].sourceWidth, 2 ) && Near( scene.lights[ (size_t) panel ].sourceHeight, 3 ) && Near( scene.lights[ (size_t) panel ].intensity, 5 ) );

        const Int32 sun = FindLight( scene, "Sun" );
        ASSERT_TRUE( sun >= 0 && ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == scene.lights[ (size_t) sun ].type && Near( scene.lights[ (size_t) sun ].intensity, 4 ) );

        const Int32 disc = FindLight( scene, "Disc" );
        ASSERT_TRUE( disc >= 0 && ASSETCONVERTER::LIGHTTYPE_RECT == scene.lights[ (size_t) disc ].type && Near( scene.lights[ (size_t) disc ].sourceWidth, 2 ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_APPROXIMATION, "disk light" ) && HasFinding( report, ASSETCONVERTER::REPORTITEM_APPROXIMATION, "cylinder light" ) );

        ASSERT_TRUE( scene.environment.skyTexture >= 0 && "equirect" == scene.environment.skyKind && Near( scene.environment.skyIntensity, 2 ) );
        ASSERT_TRUE( scene.textures[ (size_t) scene.environment.skyTexture ].sources[ 0 ].EndsWith( "sky.hdr" ) );
        ASSERT_TRUE( ASSETCONVERTER::TEXTUREUSAGE_HDR == scene.textures[ (size_t) scene.environment.skyTexture ].usage );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a skeleton with a skinned mesh, a blend shape and an animation" )
    try
    {
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" timeCodesPerSecond = 24 )\n"
            "def SkelRoot \"Rig\"\n{\n"
            "    def Skeleton \"Skel\"\n    {\n"
            "        uniform token[] joints = [\"Hip\", \"Hip/Knee\"]\n"
            "        uniform matrix4d[] bindTransforms = [((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 1, 0, 1)), ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 2, 0, 1))]\n"
            "        uniform matrix4d[] restTransforms = [((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 1, 0, 1)), ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 1, 0, 1))]\n"
            "        rel skel:animationSource = </Rig/Anim>\n    }\n"
            "    def SkelAnimation \"Anim\"\n    {\n"
            "        uniform token[] joints = [\"Hip\", \"Hip/Knee\"]\n"
            "        float3[] translations.timeSamples = { 0: [(0, 1, 0), (0, 1, 0)], 24: [(0, 1, 0), (0, 1.5, 0)] }\n"
            "        quatf[] rotations.timeSamples = { 0: [(1, 0, 0, 0), (1, 0, 0, 0)], 24: [(1, 0, 0, 0), (0.5, 0.5, 0.5, 0.5)] }\n"
            "        half3[] scales = [(1, 1, 1), (1, 1, 1)]\n"
            "        uniform token[] blendShapes = [\"Smile\"]\n"
            "        float[] blendShapeWeights.timeSamples = { 0: [0], 24: [1] }\n    }\n"
            "    def Mesh \"Body\" ( prepend apiSchemas = [\"SkelBindingAPI\"] )\n    {\n" ) + TriangleBody +
            "        rel skel:skeleton = </Rig/Skel>\n"
            "        int[] primvars:skel:jointIndices = [0, 1, 0, 1, 1, 1] ( elementSize = 2 interpolation = \"vertex\" )\n"
            "        float[] primvars:skel:jointWeights = [1, 0, 0.5, 0.5, 0, 1] ( elementSize = 2 interpolation = \"vertex\" )\n"
            "        matrix4d primvars:skel:geomBindTransform = ((1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 5, 1))\n"
            "        uniform token[] skel:blendShapes = [\"Smile\"]\n"
            "        rel skel:blendShapeTargets = [</Rig/Body/Smile>]\n"
            "        def BlendShape \"Smile\"\n        {\n"
            "            vector3f[] offsets = [(0, 0, 1), (0, 0, 2)]\n"
            "            uniform int[] pointIndices = [0, 2]\n        }\n    }\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/skel/model.usda", text, scene, report ) );

        ASSERT_TRUE( 1 == scene.skins.size() && 2 == scene.skins[ 0 ].joints.size() && 2 == scene.skins[ 0 ].inverseBindMatrices.size() );
        const Int32 skelNode = scene.FindNode( "Skel" );
        const Int32 hip = scene.FindNode( "Hip" );
        const Int32 knee = scene.FindNode( "Knee" );
        ASSERT_TRUE( skelNode >= 0 && hip >= 0 && knee >= 0 );
        ASSERT_TRUE( scene.nodes[ (size_t) hip ].parent == skelNode && scene.nodes[ (size_t) knee ].parent == hip );
        ASSERT_TRUE( (UInt32) hip == scene.skins[ 0 ].joints[ 0 ] && (UInt32) knee == scene.skins[ 0 ].joints[ 1 ] );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) hip ].transform.position.y, 1 ) && Near( scene.nodes[ (size_t) knee ].transform.position.y, 1 ) );
        // the inverse bind matrix undoes the bind position
        ASSERT_TRUE( Near( scene.skins[ 0 ].inverseBindMatrices[ 0 ]( 1, 3 ), -1 ) && Near( scene.skins[ 0 ].inverseBindMatrices[ 1 ]( 1, 3 ), -2 ) );

        const Int32 body = scene.FindNode( "Body" );
        ASSERT_TRUE( body >= 0 && 0 == scene.nodes[ (size_t) body ].skin && scene.nodes[ (size_t) body ].mesh >= 0 );
        const ASSETCONVERTER::CAssetSubMesh& sub = scene.meshes[ (size_t) scene.nodes[ (size_t) body ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 2 == sub.influencesPerVertex && 6 == sub.joints.size() && 6 == sub.weights.size() );
        ASSERT_TRUE( 0 == sub.joints[ 0 ] && 1 == sub.joints[ 1 ] && 1 == sub.joints[ 4 ] && Near( sub.weights[ 0 ], 1 ) && Near( sub.weights[ 2 ], 0.5 ) && Near( sub.weights[ 5 ], 1 ) );
        // the geometry bind transform moves the points
        ASSERT_TRUE( Near( sub.positions[ 2 ], 5 ) && Near( sub.positions[ 5 ], 5 ) && Near( sub.positions[ 3 ], 1 ) );
        ASSERT_TRUE( 1 == sub.morphTargets.size() && "Smile" == sub.morphTargets[ 0 ].name && 9 == sub.morphTargets[ 0 ].positionDeltas.size() );
        ASSERT_TRUE( Near( sub.morphTargets[ 0 ].positionDeltas[ 2 ], 1 ) && Near( sub.morphTargets[ 0 ].positionDeltas[ 5 ], 0 ) && Near( sub.morphTargets[ 0 ].positionDeltas[ 8 ], 2 ) );

        ASSERT_TRUE( 1 == scene.animations.size() );
        const ASSETCONVERTER::CAssetAnimation& animation = scene.animations[ 0 ];
        ASSERT_TRUE( "Anim" == animation.name && Near( animation.frameRate, 24 ) && Near( animation.firstFrame, 0 ) && Near( animation.lastFrame, 24 ) );
        const ASSETCONVERTER::CAssetAnimationChannel* kneeTranslation = FindChannel( animation, (UInt32) knee, ASSETCONVERTER::ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != kneeTranslation && 2 == kneeTranslation->times.size() && Near( kneeTranslation->times[ 1 ], 1 ) && Near( kneeTranslation->values[ 4 ], 1.5 ) );
        const ASSETCONVERTER::CAssetAnimationChannel* kneeRotation = FindChannel( animation, (UInt32) knee, ASSETCONVERTER::ANIMATIONPATH_ROTATION );
        // the quaternion is x, y, z, w in the model and w, x, y, z in the file
        ASSERT_TRUE( GUCEF_NULL != kneeRotation && 8 == kneeRotation->values.size() && Near( kneeRotation->values[ 3 ], 1 ) && Near( kneeRotation->values[ 4 ], 0.5 ) && Near( kneeRotation->values[ 7 ], 0.5 ) );
        const ASSETCONVERTER::CAssetAnimationChannel* weights = FindChannel( animation, (UInt32) body, ASSETCONVERTER::ANIMATIONPATH_WEIGHTS );
        ASSERT_TRUE( GUCEF_NULL != weights && 1 == weights->targetNames.size() && "Smile" == weights->targetNames[ 0 ] && 2 == weights->values.size() && Near( weights->values[ 1 ], 1 ) );
        // no samples for the scales: no scale channels
        ASSERT_TRUE( GUCEF_NULL == FindChannel( animation, (UInt32) knee, ASSETCONVERTER::ANIMATIONPATH_SCALE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a point instancer gives a batch per prototype with the prototype meshes merged" )
    try
    {
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\n"
            "def PointInstancer \"Scatter\"\n{\n"
            "    rel prototypes = [</Scatter/Protos/A>, </Scatter/Protos/B>]\n"
            "    int[] protoIndices = [0, 1, 0, 0]\n"
            "    point3f[] positions = [(0, 0, 0), (10, 0, 0), (20, 0, 0), (30, 0, 0)]\n"
            "    quath[] orientations = [(1, 0, 0, 0), (1, 0, 0, 0), (0.7071068, 0, 0.7071068, 0), (1, 0, 0, 0)]\n"
            "    float3[] scales = [(1, 1, 1), (2, 2, 2), (1, 1, 1), (1, 1, 1)]\n"
            "    int64[] invisibleIds = [3]\n"
            "    def Scope \"Protos\"\n    {\n"
            "        def Xform \"A\"\n        {\n            def Mesh \"Tri\"\n            {\n" ) + TriangleBody + "            }\n        }\n"
            "        def Xform \"B\"\n        {\n"
            "            double3 xformOp:translate = (0, 1, 0)\n            uniform token[] xformOpOrder = [\"xformOp:translate\"]\n"
            "            def Mesh \"Tri\"\n            {\n" + TriangleBody + "            }\n        }\n    }\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/instancer/model.usda", text, scene, report ) );
        ASSERT_TRUE( 2 == scene.instanceBatches.size() && 2 == scene.meshes.size() );
        const Int32 node = scene.FindNode( "Scatter" );
        ASSERT_TRUE( node >= 0 && (UInt32) node == scene.instanceBatches[ 0 ].node );
        // the prototypes below the instancer are not nodes of the scene
        ASSERT_TRUE( scene.FindNode( "Tri" ) < 0 && scene.FindNode( "Protos" ) < 0 );
        const ASSETCONVERTER::CAssetInstanceBatch& a = scene.instanceBatches[ 0 ];
        const ASSETCONVERTER::CAssetInstanceBatch& b = scene.instanceBatches[ 1 ];
        ASSERT_TRUE( "Scatter_A" == a.name && 2 == a.GetInstanceCount() && 1 == b.GetInstanceCount() );
        Float32 t[ 3 ], r[ 4 ], s[ 3 ];
        a.GetInstance( 1, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 20 ) && Near( r[ 1 ], 0.70710678 ) && Near( r[ 3 ], 0.70710678 ) && Near( r[ 0 ], 0 ) && Near( s[ 0 ], 1 ) );
        b.GetInstance( 0, t, r, s );
        ASSERT_TRUE( Near( t[ 0 ], 10 ) && Near( s[ 1 ], 2 ) && Near( r[ 3 ], 1 ) );
        // the transform of the prototype is part of its mesh
        ASSERT_TRUE( Near( scene.meshes[ (size_t) b.mesh ].subMeshes[ 0 ].positions[ 1 ], 1 ) && Near( scene.meshes[ (size_t) a.mesh ].subMeshes[ 0 ].positions[ 1 ], 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: an animated transform becomes translation, rotation and scale channels in seconds" )
    try
    {
        const CORE::CString text =
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" timeCodesPerSecond = 24 )\n"
            "def Xform \"Mover\"\n{\n"
            "    double3 xformOp:translate.timeSamples = { 0: (0, 0, 0), 48: (10, 0, 0) }\n"
            "    uniform token[] xformOpOrder = [\"xformOp:translate\"]\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/anim/model.usda", text, scene, report ) );
        ASSERT_TRUE( 1 == scene.animations.size() );
        const ASSETCONVERTER::CAssetAnimation& animation = scene.animations[ 0 ];
        const Int32 mover = scene.FindNode( "Mover" );
        ASSERT_TRUE( mover >= 0 && 3 == animation.channels.size() );
        const ASSETCONVERTER::CAssetAnimationChannel* translation = FindChannel( animation, (UInt32) mover, ASSETCONVERTER::ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != translation && 2 == translation->times.size() && Near( translation->times[ 1 ], 2 ) && Near( translation->values[ 3 ], 10 ) );
        ASSERT_TRUE( Near( animation.frameRate, 24 ) && Near( animation.firstFrame, 0 ) && Near( animation.lastFrame, 48 ) );
        ASSERT_TRUE( GUCEF_NULL != FindChannel( animation, (UInt32) mover, ASSETCONVERTER::ANIMATIONPATH_ROTATION ) && GUCEF_NULL != FindChannel( animation, (UInt32) mover, ASSETCONVERTER::ANIMATIONPATH_SCALE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: what is not converted is reported and what is not part of the scene is left out" )
    try
    {
        const CORE::CString text = CORE::CString(
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\n"
            "def Xform \"A\"\n{\n"
            "    def BasisCurves \"Hair\" { }\n"
            "    def Points \"Dots\" { }\n"
            "    def Sphere \"Ball\" { double radius = 1 }\n"
            "    def Mesh \"Hidden\"\n    {\n        token visibility = \"invisible\"\n" ) + TriangleBody + "    }\n"
            "    def Mesh \"Guide\"\n    {\n        uniform token purpose = \"guide\"\n" + TriangleBody + "    }\n"
            "    def Mesh \"Off\" ( active = false )\n    {\n" + TriangleBody + "    }\n"
            "    def Mesh \"Good\"\n    {\n" + TriangleBody + "    }\n"
            "    def Volume \"Smoke\" { }\n}\n"
            "class Mesh \"Template\"\n{\n" + TriangleBody + "}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/skipped/model.usda", text, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() );
        ASSERT_TRUE( scene.FindNode( "Good" ) >= 0 && scene.FindNode( "Hidden" ) < 0 && scene.FindNode( "Guide" ) < 0 && scene.FindNode( "Off" ) < 0 && scene.FindNode( "Template" ) < 0 );
        ASSERT_TRUE( scene.FindNode( "Hair" ) < 0 && scene.FindNode( "Dots" ) < 0 && scene.FindNode( "Ball" ) < 0 );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "BasisCurves" ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "Points" ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "Sphere" ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "invisible" ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "guide" ) );
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "Volume" ) );
        // what was converted is told too
        ASSERT_TRUE( HasFinding( report, ASSETCONVERTER::REPORTITEM_INFO, "Converted" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: references, and instances that share the mesh of their prototype" )
    try
    {
        ASSERT_TRUE( WriteWorkText( "importer/comp/part.usda", ( CORE::CString( "#usda 1.0\ndef Xform \"Part\"\n{\n    def Mesh \"Tri\"\n    {\n" ) + TriangleBody + "    }\n}\n" ).C_String() ) );
        const CORE::CString text =
            "#usda 1.0\n( metersPerUnit = 1 upAxis = \"Y\" )\n"
            "def Xform \"World\" ( references = @./part.usda@</Part> )\n{\n}\n"
            "def Xform \"I1\" ( instanceable = true references = @./part.usda@</Part> )\n{\n}\n"
            "def Xform \"I2\" ( instanceable = true references = @./part.usda@</Part> )\n{\n"
            "    double3 xformOp:translate = (5, 0, 0)\n    uniform token[] xformOpOrder = [\"xformOp:translate\"]\n}\n";
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportText( importer, "importer/comp/root.usda", text, scene, report ) );
        const Int32 world = scene.FindNode( "World" );
        ASSERT_TRUE( world >= 0 && 1 == scene.nodes[ (size_t) world ].children.size() );
        const Int32 worldTri = (Int32) scene.nodes[ (size_t) world ].children[ 0 ];
        ASSERT_TRUE( "Tri" == scene.nodes[ (size_t) worldTri ].name && scene.nodes[ (size_t) worldTri ].mesh >= 0 );
        const Int32 i1 = scene.FindNode( "I1" );
        const Int32 i2 = scene.FindNode( "I2" );
        ASSERT_TRUE( i1 >= 0 && i2 >= 0 && 1 == scene.nodes[ (size_t) i1 ].children.size() && 1 == scene.nodes[ (size_t) i2 ].children.size() );
        const Int32 mesh1 = scene.nodes[ scene.nodes[ (size_t) i1 ].children[ 0 ] ].mesh;
        const Int32 mesh2 = scene.nodes[ scene.nodes[ (size_t) i2 ].children[ 0 ] ].mesh;
        ASSERT_TRUE( mesh1 >= 0 && mesh1 == mesh2 );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) i2 ].transform.position.x, 5 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a crate file is read like a text file" )
    try
    {
        CUsdLayer layer;
        UsdStartLayer( layer );
        UsdAddPrim( layer, "/Tri", 0, "Mesh" );
        UsdAddAttribute( layer, "/Tri", "faceVertexCounts", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 1, 3, 0 ) );
        UsdAddAttribute( layer, "/Tri", "faceVertexIndices", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 3, 0, 1 ) );
        CUsdValue points;
        points.SetNumeric( CUsdValue::SCALAR_FLOAT, CUsdValue::SHAPE_VECTOR, 3, true );
        const Float64 coordinates[ 9 ] = { 0, 0, 0, 2, 0, 0, 0, 3, 0 };
        for ( UInt32 c=0; c<9; ++c )
            points.AppendReal( coordinates[ c ] );
        UsdAddAttribute( layer, "/Tri", "points", "point3f[]", points );
        CTestCrateWriter writer;
        TByteVector bytes;
        CORE::CString error;
        ASSERT_TRUE( writer.Write( layer, bytes, error ) );
        ASSERT_TRUE( WriteWorkFile( "importer/crate/model.usdc", bytes ) );

        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( importer.Import( WorkDiskPath( "importer/crate/model.usdc" ), context, scene, report ) );
        ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        const ASSETCONVERTER::CAssetSubMesh& sub = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 3 == sub.GetVertexCount() && 1 == sub.GetTriangleCount() && Near( sub.positions[ 3 ], 2 ) && Near( sub.positions[ 7 ], 3 ) );
        ASSERT_TRUE( scene.FindNode( "Tri" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Importer: a file that is no USD file fails with an error in the report" )
    try
    {
        CUsdImporter importer;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_FALSE( ImportText( importer, "importer/bad/model.usda", "this is not a layer {{{\n", scene, report ) );
        ASSERT_TRUE( report.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) > 0 );
        ASSETCONVERTER::CAssetScene missing;
        ASSETCONVERTER::CConversionReport missingReport;
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_FALSE( importer.Import( WorkDiskPath( "importer/bad/nothere.usda" ), context, missing, missingReport ) );
        ASSERT_TRUE( missingReport.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
