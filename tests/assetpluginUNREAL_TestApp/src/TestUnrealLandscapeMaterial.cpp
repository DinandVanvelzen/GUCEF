/*
 *  assetpluginUNREAL_TestApp: Tests of the landscape material reader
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucef_test_framework.h"

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#include "assetpluginUNREAL_CUnrealMaterialLowering.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALLOWERING_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#include "assetpluginUNREAL_CUnrealLandscapeLayerBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H ? */

#include <math.h>
#include <exception>

#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "CDynamicBuffer.h"
#include "gucefMATH_ColourFunctions.h"
#include "AssetConverterLib.h"
#include "TestUnrealSupport.h"
#include "TestUnrealLandscapeMaterial.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ERRORHERE       GUCEF_TESTFW_ERRORHERE

namespace {

typedef CUnrealMaterialGraph::SNode TNode;

TNode&
AddExpression( CUnrealMaterialGraph& graph, Int32 index, const char* className )
{
    TNode& node = graph.nodes[ index ];
    node.className = className;
    node.name = CORE::CString( className ) + "_" + CORE::Int32ToString( index );
    return node;
}

void
SetProperty( TNode& node, const char* name, const CORE::CVariant& value )
{
    node.properties.AddChild( name )->SetValue( value );
}

void
Connect( TNode& node, const char* key, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    node.inputs[ key ] = link;
}

void
ConnectMasked( TNode& node, const char* key, Int32 from, UInt32 channel )
{
    Connect( node, key, from );
    node.inputs[ key ].masked = true;
    node.inputs[ key ].components[ channel ] = true;
}

/** A landscape layer blend with the named layers; 'layerCount' of them */
TNode&
AddBlend( CUnrealMaterialGraph& graph, Int32 index, const char* const* names, const char* const* blendTypes, UInt32 layerCount )
{
    TNode& blend = AddExpression( graph, index, "LandscapeLayerBlend" );
    CORE::CDataNode* layers = blend.properties.AddChild( "Layers" );
    for ( UInt32 i=0; i<layerCount; ++i )
    {
        CORE::CDataNode* layer = layers->AddChild( CORE::UInt32ToString( i ) );
        layer->AddChild( "LayerName" )->SetValue( CORE::CVariant( CORE::CString( names[ i ] ) ) );
        layer->AddChild( "BlendType" )->SetValue( CORE::CVariant( CORE::CString( blendTypes[ i ] ) ) );
    }
    return blend;
}

CORE::CDataNode*
SetColour( TNode& node, const char* name, Float32 r, Float32 g, Float32 b )
{
    CORE::CDataNode* colour = node.properties.AddChild( name );
    colour->SetAttribute( "r", r ); colour->SetAttribute( "g", g ); colour->SetAttribute( "b", b ); colour->SetAttribute( "a", 1.0f );
    return colour;
}

/** Answers every texture with the same colour */
class CFixedSampler : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = 0.8f; rgba[ 1 ] = 0.6f; rgba[ 2 ] = 0.4f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

void
SetOutput( CUnrealMaterialGraph& graph, const char* name, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    graph.outputs[ name ] = link;
}

/** No texture is read: the graphs of the lowering tests sample none */
class CNoGraphTextures : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        return false;
    }
};

/** A layer of a landscape material, filled by hand */
CUnrealLandscapeMaterialReader::SLayerSurface
MakeLayer( const char* name, const char* blendType, Int32 blendNode, UInt32 layerIndex, Float32 repeats, Float32 rotation, bool heightConnected )
{
    CUnrealLandscapeMaterialReader::SLayerSurface layer;
    layer.layerName = name;
    layer.blendType = blendType;
    layer.blendNode = blendNode;
    layer.layerIndex = layerIndex;
    layer.uvPerQuad[ 0 ] = layer.uvPerQuad[ 1 ] = repeats;
    layer.rotation = rotation;
    layer.heightConnected = heightConnected;
    return layer;
}

bool
Evaluate( const MATERIAL::CMaterialGraph& graph, const char* output, const MATERIAL::CMaterialGraphEvaluator::SContext& context, Float32 out[ 4 ], UInt32& width )
{
    CNoGraphTextures textures;
    MATERIAL::CMaterialGraphEvaluator evaluator( graph, textures );
    return evaluator.Evaluate( output, context, out, width ) && evaluator.GetProblems().empty();
}

bool
NearTo( Float32 a, Float32 b )
{
    return fabsf( a - b ) <= 1.0e-4f;
}

void
SetConstant3( TNode& node, Float32 r, Float32 g, Float32 b )
{
    SetColour( node, "Constant", r, g, b );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealLandscapeMaterialTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LandscapeMaterial" );

    GUCEF_TESTFW_TESTCASE( "Landscape material: base colour, tint, tiling, normal and roughness channel of a layer" )
    try
    {
        CUnrealResolvedMaterial material;
        material.textures[ "Color_01" ] = "/Game/T_Sand_D";
        material.textures[ "Normal_01" ] = "/Game/T_Sand_N";
        material.textures[ "ORM_01" ] = "/Game/T_Sand_ORM";
        CUnrealMaterialGraph& g = material.graph;

        // MaterialAttributes <- MakeMaterialAttributes <- one blend node per attribute
        TNode& make = AddExpression( g, 10, "MakeMaterialAttributes" );
        Connect( make, "BaseColor", 20 ); Connect( make, "Normal", 21 ); Connect( make, "Roughness", 22 );
        SetOutput( g, "MaterialAttributes", 10 );
        const char* const names[] = { "Sand" };
        const char* const types[] = { "LB_HeightBlend" };
        TNode& colourBlend = AddBlend( g, 20, names, types, 1 );
        TNode& normalBlend = AddBlend( g, 21, names, types, 1 );
        TNode& roughBlend = AddBlend( g, 22, names, types, 1 );
        Connect( colourBlend, "Layers[0].LayerInput", 2 );
        Connect( normalBlend, "Layers[0].LayerInput", 5 );
        Connect( roughBlend, "Layers[0].LayerInput", 6 );

        // colour: texture sample times the tint; coordinates: texture coordinate times the tiling parameter
        TNode& tintMultiply = AddExpression( g, 2, "Multiply" );
        Connect( tintMultiply, "A", 3 ); Connect( tintMultiply, "B", 4 );
        TNode& colourSample = AddExpression( g, 3, "TextureSampleParameter2D" );
        SetProperty( colourSample, "ParameterName", CORE::CVariant( CORE::CString( "Color_01" ) ) );
        Connect( colourSample, "Coordinates", 7 );
        TNode& tint = AddExpression( g, 4, "VectorParameter" );
        SetProperty( tint, "ParameterName", CORE::CVariant( CORE::CString( "Tint_01" ) ) );
        SetColour( tint, "DefaultValue", 0.5f, 0.5f, 0.5f );
        TNode& normalSample = AddExpression( g, 5, "TextureSampleParameter2D" );
        SetProperty( normalSample, "ParameterName", CORE::CVariant( CORE::CString( "Normal_01" ) ) );
        TNode& roughSample = AddExpression( g, 6, "TextureSampleParameter2D" );
        SetProperty( roughSample, "ParameterName", CORE::CVariant( CORE::CString( "ORM_01" ) ) );
        TNode& roughMask = AddExpression( g, 11, "ComponentMask" );
        Connect( roughMask, "Input", 6 );
        Connect( roughBlend, "Layers[0].LayerInput", 11 );
        SetProperty( roughMask, "G", CORE::CVariant( true ) );
        TNode& coordinates = AddExpression( g, 7, "Multiply" );
        Connect( coordinates, "A", 8 ); Connect( coordinates, "B", 9 );
        AddExpression( g, 8, "TextureCoordinate" );
        TNode& tiling = AddExpression( g, 9, "ScalarParameter" );
        SetProperty( tiling, "ParameterName", CORE::CVariant( CORE::CString( "Tiling" ) ) );
        SetProperty( tiling, "DefaultValue", CORE::CVariant( 0.125f ) );

        CUnrealLandscapeMaterialReader::TLayerSurfaceVector layers;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 1 == layers.size() );
        const CUnrealLandscapeMaterialReader::SLayerSurface& sand = layers[ 0 ];
        ASSERT_TRUE( "Sand" == sand.layerName && "HeightBlend" == sand.blendType );
        ASSERT_TRUE( "/Game/T_Sand_D" == sand.baseColorTexture && "/Game/T_Sand_N" == sand.normalTexture );
        ASSERT_TRUE( 0.5f == sand.tint[ 0 ] && 0.5f == sand.tint[ 1 ] && 0.5f == sand.tint[ 2 ] );
        ASSERT_TRUE( 0.125f == sand.uvPerQuad[ 0 ] && 0.125f == sand.uvPerQuad[ 1 ] );
        ASSERT_TRUE( "/Game/T_Sand_ORM" == sand.roughnessTexture && 1 == sand.roughnessChannel && sand.roughnessValue < 0.0f );
        ASSERT_TRUE( notes.empty() );

        // the instance parameter overrides the default of the tiling
        material.scalars[ "Tiling" ] = 0.25;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 0.25f == layers[ 0 ].uvPerQuad[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape material: layer coordinates, a layer without inputs, a static switch, a function call, a material without a blend" )
    try
    {
        CUnrealResolvedMaterial material;
        material.switches[ "UseDetail" ] = true;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        const char* const names[] = { "Grass", "Rock" };
        const char* const types[] = { "LB_WeightBlend", "LB_AlphaBlend" };
        TNode& blend = AddBlend( g, 20, names, types, 2 );
        Connect( blend, "Layers[0].LayerInput", 2 );     // layer 1 has no input

        // Grass: StaticSwitch( UseDetail ) -> A: a reroute to a texture sample with LandscapeLayerCoords (scale 8, rotation 30)
        TNode& select = AddExpression( g, 2, "StaticSwitchParameter" );
        SetProperty( select, "ParameterName", CORE::CVariant( CORE::CString( "UseDetail" ) ) );
        Connect( select, "A", 3 ); Connect( select, "B", 4 );
        TNode& reroute = AddExpression( g, 3, "Reroute" );
        Connect( reroute, "Input", 5 );
        TNode& sample = AddExpression( g, 5, "TextureSample" );
        CORE::CDataNode* texture = sample.properties.AddChild( "Texture" );
        texture->SetAttribute( "path", CORE::CString( "/Game/T_Grass_D" ) );
        Connect( sample, "Coordinates", 6 );
        TNode& layerCoords = AddExpression( g, 6, "LandscapeLayerCoords" );
        SetProperty( layerCoords, "MappingScale", CORE::CVariant( 8.0f ) );
        SetProperty( layerCoords, "MappingRotation", CORE::CVariant( 30.0f ) );
        TNode& other = AddExpression( g, 4, "TextureSample" );
        other.properties.AddChild( "Texture" )->SetAttribute( "path", CORE::CString( "/Game/T_Other_D" ) );

        CUnrealLandscapeMaterialReader::TLayerSurfaceVector layers;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 2 == layers.size() && "Grass" == layers[ 0 ].layerName && "Rock" == layers[ 1 ].layerName );
        ASSERT_TRUE( "WeightBlend" == layers[ 0 ].blendType && "AlphaBlend" == layers[ 1 ].blendType );
        ASSERT_TRUE( "/Game/T_Grass_D" == layers[ 0 ].baseColorTexture && 0.125f == layers[ 0 ].uvPerQuad[ 0 ] && 30.0f == layers[ 0 ].rotation );
        ASSERT_TRUE( layers[ 1 ].baseColorTexture.IsNULLOrEmpty() && 1 == notes.size() && notes[ 0 ].HasSubstr( "Rock" ) >= 0 );

        // the switch off takes the other branch
        material.switches[ "UseDetail" ] = false;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( "/Game/T_Other_D" == layers[ 0 ].baseColorTexture );

        // world position coordinates are converted and noted, unknown ones tile 1/8
        TNode& world = AddExpression( g, 7, "AbsoluteWorldPosition" );
        ( void ) world;
        TNode& divide = AddExpression( g, 8, "Divide" );
        Connect( divide, "A", 7 );
        SetProperty( divide, "ConstB", CORE::CVariant( 400.0f ) );
        Connect( other, "Coordinates", 8 );
        notes.clear();
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 0.25f == layers[ 0 ].uvPerQuad[ 0 ] && !notes.empty() );

        // no blend at all
        CUnrealResolvedMaterial plain;
        TNode& constant = AddExpression( plain.graph, 1, "Constant" );
        ( void ) constant;
        SetOutput( plain.graph, "BaseColor", 1 );
        ASSERT_TRUE( !CUnrealLandscapeMaterialReader::ReadGraph( plain, layers, notes, error ) && !error.IsNULLOrEmpty() && layers.empty() );
        CUnrealResolvedMaterial empty;
        ASSERT_TRUE( !CUnrealLandscapeMaterialReader::ReadGraph( empty, layers, notes, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Landscape layer evaluation: the blend gives the input of the layer, layer samples are 1 and 0, the attributes are selected by name" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        const char* const names[] = { "A", "B" };
        const char* const types[] = { "LB_WeightBlend", "LB_WeightBlend" };
        TNode& blend = AddBlend( g, 20, names, types, 2 );
        Connect( blend, "Layers[0].LayerInput", 2 );
        Connect( blend, "Layers[1].LayerInput", 3 );
        TNode& red = AddExpression( g, 2, "VectorParameter" );
        SetColour( red, "DefaultValue", 1.0f, 0.0f, 0.0f );
        TNode& green = AddExpression( g, 3, "VectorParameter" );
        SetColour( green, "DefaultValue", 0.0f, 1.0f, 0.0f );
        TNode& make = AddExpression( g, 10, "MakeMaterialAttributes" );
        Connect( make, "BaseColor", 20 ); Connect( make, "Roughness", 4 ); Connect( make, "Metallic", 5 );
        TNode& roughness = AddExpression( g, 4, "ScalarParameter" );
        SetProperty( roughness, "DefaultValue", CORE::CVariant( 0.3f ) );
        TNode& sample = AddExpression( g, 5, "LandscapeLayerSample" );
        SetProperty( sample, "ParameterName", CORE::CVariant( CORE::CString( "B" ) ) );
        SetOutput( g, "MaterialAttributes", 10 );

        CFixedSampler sampler;
        CUnrealMaterialGraphEvaluator evaluator( material, sampler );
        CUnrealMaterialGraphEvaluator::SValue value;
        ASSERT_TRUE( evaluator.HasOutput( "BaseColor" ) && evaluator.HasOutput( "Roughness" ) && !evaluator.HasOutput( "Normal" ) );
        evaluator.SetLandscapeLayer( "B" );
        ASSERT_TRUE( evaluator.Evaluate( "BaseColor", 0.0f, 0.0f, value ) && 0.0f == value.Get( 0 ) && 1.0f == value.Get( 1 ) );
        ASSERT_TRUE( evaluator.Evaluate( "Metallic", 0.0f, 0.0f, value ) && 1.0f == value.Get( 0 ) );
        ASSERT_TRUE( evaluator.Evaluate( "Roughness", 0.0f, 0.0f, value ) && 0.3f == value.Get( 0 ) );
        evaluator.SetLandscapeLayer( "A" );
        ASSERT_TRUE( evaluator.Evaluate( "BaseColor", 0.0f, 0.0f, value ) && 1.0f == value.Get( 0 ) && 0.0f == value.Get( 1 ) );
        ASSERT_TRUE( evaluator.Evaluate( "Metallic", 0.0f, 0.0f, value ) && 0.0f == value.Get( 0 ) );
        evaluator.SetLandscapeLayer( "C" );
        ASSERT_TRUE( evaluator.Evaluate( "BaseColor", 0.0f, 0.0f, value ) && 0.0f == value.Get( 0 ) && 0.0f == value.Get( 1 ) );
        ASSERT_TRUE( !evaluator.Evaluate( "Normal", 0.0f, 0.0f, value ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape layer baker: the tint and the texture are in the baked picture of the layer" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        const char* const names[] = { "Sand" };
        const char* const types[] = { "LB_WeightBlend" };
        TNode& blend = AddBlend( g, 20, names, types, 1 );
        Connect( blend, "Layers[0].LayerInput", 2 );
        TNode& multiply = AddExpression( g, 2, "Multiply" );
        Connect( multiply, "A", 3 ); Connect( multiply, "B", 4 );
        TNode& texture = AddExpression( g, 3, "TextureSample" );
        texture.properties.AddChild( "Texture" )->SetAttribute( "path", CORE::CString( "/Game/T_Sand_D" ) );
        TNode& tint = AddExpression( g, 4, "VectorParameter" );
        SetColour( tint, "DefaultValue", 0.5f, 0.5f, 0.5f );

        CFixedSampler sampler;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        report.SelectAsset( "Baker" );
        const Float32 uvPerQuad[ 2 ] = { 0.125f, 0.125f };
        CUnrealLandscapeLayerBaker::SBaked baked;
        CORE::CString error;
        ASSERT_TRUE( CUnrealLandscapeLayerBaker::Bake( material, "Sand", uvPerQuad, sampler, 4, WorkVfsPath( "landscape_bake" ), "Terrain_Sand", scene, report, baked, error ) );
        ASSERT_TRUE( 4 == baked.size && 0 == baked.baseColorTexture && 1 == scene.textures.size() && baked.normalTexture < 0 && baked.packedTexture < 0 );
        ASSERT_TRUE( ASSETCONVERTER::TEXTUREUSAGE_COLOUR == scene.textures[ 0 ].usage && 1 == scene.textures[ 0 ].sources.size() );
        // the file is a PNG; the pixels are what the evaluator gives for the layer: texture * tint, quantised in sRGB
        CORE::CDynamicBuffer png;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( png, scene.textures[ 0 ].sources[ 0 ], "rb" ) && png.GetDataSize() > 8 );
        ASSERT_TRUE( 0x89 == static_cast< const UInt8* >( png.GetConstBufferPtr() )[ 0 ] && 'P' == static_cast< const UInt8* >( png.GetConstBufferPtr() )[ 1 ] && 'N' == static_cast< const UInt8* >( png.GetConstBufferPtr() )[ 2 ] && 'G' == static_cast< const UInt8* >( png.GetConstBufferPtr() )[ 3 ] );
        CUnrealMaterialGraphEvaluator evaluator( material, sampler );
        evaluator.SetLandscapeLayer( "Sand" );
        CUnrealMaterialGraphEvaluator::SValue value;
        ASSERT_TRUE( evaluator.Evaluate( "BaseColor", 0.0f, 0.0f, value ) );
        ASSERT_TRUE( 0.4f == value.Get( 0 ) && 0.3f == value.Get( 1 ) && 0.2f == value.Get( 2 ) );

        // a graph without base colour cannot be baked
        CUnrealResolvedMaterial empty;
        ASSERT_TRUE( !CUnrealLandscapeLayerBaker::Bake( empty, "Sand", uvPerQuad, sampler, 4, WorkVfsPath( "landscape_bake" ), "Terrain_Sand", scene, report, baked, error ) && !error.IsNULLOrEmpty() );

        // the grass outputs of the material
        TNode& grassOutput = AddExpression( g, 30, "LandscapeGrassOutput" );
        CORE::CDataNode* grassTypes = grassOutput.properties.AddChild( "GrassTypes" );
        CORE::CDataNode* entry = grassTypes->AddChild( "0" );
        entry->AddChild( "Name" )->SetValue( CORE::CVariant( CORE::CString( "Sand" ) ) );
        entry->AddChild( "GrassType" )->SetAttribute( "path", CORE::CString( "/Game/GT_Tufts" ) );
        CUnrealLandscapeMaterialReader::TLayerSurfaceVector layers;
        CUnrealLandscapeMaterialReader::TGrassOutputVector grass;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error, &grass ) );
        ASSERT_TRUE( 1 == grass.size() && "/Game/GT_Tufts" == grass[ 0 ].grassType && "Sand" == grass[ 0 ].input );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape height: HeightInput and ConstHeightInput of a layer are read; a constant input is baked as a value, a varying one as a picture of the layer tile" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        const char* const names[] = { "Rock", "Moss" };
        const char* const types[] = { "LB_HeightBlend", "LB_HeightBlend" };
        TNode& blend = AddBlend( g, 20, names, types, 2 );
        Connect( blend, "Layers[0].LayerInput", 2 );
        Connect( blend, "Layers[0].HeightInput", 3 );
        Connect( blend, "Layers[1].LayerInput", 2 );
        blend.properties.FindChild( "Layers" )->GetChildAtIndex( 1 )->AddChild( "ConstHeightInput" )->SetValue( CORE::CVariant( 0.25f ) );
        TNode& colour = AddExpression( g, 2, "VectorParameter" );
        SetColour( colour, "DefaultValue", 0.5f, 0.5f, 0.5f );
        TNode& height = AddExpression( g, 3, "ScalarParameter" );
        SetProperty( height, "DefaultValue", CORE::CVariant( 0.3f ) );

        CUnrealLandscapeMaterialReader::TLayerSurfaceVector layers;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 2 == layers.size() );
        ASSERT_TRUE( 20 == layers[ 0 ].blendNode && 0 == layers[ 0 ].layerIndex && layers[ 0 ].heightConnected && 0.0f == layers[ 0 ].heightConstant );
        ASSERT_TRUE( 20 == layers[ 1 ].blendNode && 1 == layers[ 1 ].layerIndex && !layers[ 1 ].heightConnected && 0.25f == layers[ 1 ].heightConstant );

        // a constant HeightInput: the value, no picture
        CFixedSampler sampler;
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        CUnrealLandscapeLayerBaker::SHeightBaked baked;
        CORE::CString bakeError;
        const Float32 uvPerQuad[ 2 ] = { 0.125f, 0.125f };
        ASSERT_TRUE( CUnrealLandscapeLayerBaker::BakeHeight( material, 20, 0, "Rock", uvPerQuad, sampler, 8, WorkVfsPath( "landscapeheight" ), "LS_Rock", scene, report, baked, bakeError ) );
        ASSERT_TRUE( baked.texture < 0 && 0.3f == baked.constant && scene.textures.empty() );

        // a varying HeightInput: frac( TextureCoordinate ).r over the 8 quads of the repeat: a picture of the tile, grey, rising along u
        TNode& coordinate = AddExpression( g, 4, "TextureCoordinate" );
        ( void ) coordinate;
        TNode& fraction = AddExpression( g, 5, "Frac" );
        Connect( fraction, "Input", 4 );
        ConnectMasked( blend, "Layers[0].HeightInput", 5, 0 );
        ASSERT_TRUE( CUnrealLandscapeLayerBaker::BakeHeight( material, 20, 0, "Rock", uvPerQuad, sampler, 16, WorkVfsPath( "landscapeheight" ), "LS_Rock", scene, report, baked, bakeError ) );
        ASSERT_TRUE( baked.texture >= 0 && 1 == scene.textures.size() && 16 == baked.size );
        ASSERT_TRUE( !scene.textures.empty() && 1 == scene.textures[ 0 ].sources.size() && ASSETCONVERTER::TEXTUREUSAGE_MASK == scene.textures[ 0 ].usage );

        // a layer whose input is not connected cannot be evaluated by BakeHeight
        ASSERT_TRUE( !CUnrealLandscapeLayerBaker::BakeHeight( material, 20, 1, "Moss", uvPerQuad, sampler, 8, WorkVfsPath( "landscapeheight" ), "LS_Moss", scene, report, baked, bakeError ) && !bakeError.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape layer lowering: the input of the layer by name, samples, weights and switches, outputs and the height of a height blend" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        SetOutput( g, "Roughness", 21 );
        const char* const names[] = { "Grass", "Rock", "Mud" };
        const char* const types[] = { "LB_WeightBlend", "LB_HeightBlend", "LB_WeightBlend" };
        TNode& colourBlend = AddBlend( g, 20, names, types, 3 );
        TNode& roughBlend = AddBlend( g, 21, names, types, 3 );
        // Grass: LandscapeLayerWeight( Base 0.1, Layer ( 0.2, 0.3, 0.4 ) ) is base + layer for the layer of the sample
        TNode& weight = AddExpression( g, 2, "LandscapeLayerWeight" );
        SetProperty( weight, "ParameterName", CORE::CVariant( CORE::CString( "Grass" ) ) );
        Connect( weight, "Base", 3 ); Connect( weight, "Layer", 4 );
        SetConstant3( AddExpression( g, 3, "Constant3Vector" ), 0.1f, 0.1f, 0.1f );
        SetConstant3( AddExpression( g, 4, "Constant3Vector" ), 0.2f, 0.3f, 0.4f );
        Connect( colourBlend, "Layers[0].LayerInput", 2 );
        // Rock: a switch on the layer Grass: the layer that is lowered is not Grass
        TNode& select = AddExpression( g, 5, "LandscapeLayerSwitch" );
        SetProperty( select, "ParameterName", CORE::CVariant( CORE::CString( "Grass" ) ) );
        Connect( select, "LayerUsed", 6 ); Connect( select, "LayerNotUsed", 7 );
        SetConstant3( AddExpression( g, 6, "Constant3Vector" ), 1.0f, 0.0f, 0.0f );
        SetConstant3( AddExpression( g, 7, "Constant3Vector" ), 0.0f, 1.0f, 0.0f );
        Connect( colourBlend, "Layers[1].LayerInput", 5 );
        // Mud: the sample of its own layer, times a colour
        TNode& mud = AddExpression( g, 8, "Multiply" );
        Connect( mud, "A", 9 ); Connect( mud, "B", 10 );
        SetProperty( AddExpression( g, 9, "LandscapeLayerSample" ), "ParameterName", CORE::CVariant( CORE::CString( "Mud" ) ) );
        SetConstant3( AddExpression( g, 10, "Constant3Vector" ), 0.6f, 0.5f, 0.4f );
        Connect( colourBlend, "Layers[2].LayerInput", 8 );
        // roughness: Rock only
        SetProperty( AddExpression( g, 11, "Constant" ), "R", CORE::CVariant( 0.7f ) );
        Connect( roughBlend, "Layers[1].LayerInput", 11 );
        // the height of Rock: the layer coordinates along u, scale 8
        TNode& coords = AddExpression( g, 12, "LandscapeLayerCoords" );
        SetProperty( coords, "MappingScale", CORE::CVariant( 8.0f ) );
        ConnectMasked( colourBlend, "Layers[1].HeightInput", 12, 0 );

        const Float32 quadSize[ 2 ] = { 200.0f, 200.0f };
        MATERIAL::CMaterialGraphEvaluator::SContext context;
        Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        UInt32 width = 0;

        // Grass: base + layer; roughness is the default of the material input (no layer input): 0
        CUnrealMaterialLowering grass( material );
        MATERIAL::CMaterialGraph grassGraph;
        const CUnrealLandscapeMaterialReader::SLayerSurface grassLayer = MakeLayer( "Grass", "WeightBlend", 20, 0, 0.125f, 0.0f, false );
        ASSERT_TRUE( grass.LowerLandscapeLayer( grassGraph, grassLayer, quadSize ) );
        ASSERT_TRUE( Evaluate( grassGraph, "baseColor", context, out, width ) && 3 == width && NearTo( out[ 0 ], 0.3f ) && NearTo( out[ 1 ], 0.4f ) && NearTo( out[ 2 ], 0.5f ) );
        ASSERT_TRUE( grassGraph.outputs.end() == grassGraph.outputs.find( "layerHeight" ) && grassGraph.outputs.end() == grassGraph.outputs.find( "normal" ) );
        ASSERT_TRUE( grassGraph.outputs.end() != grassGraph.outputs.find( "metallic" ) && grassGraph.outputs.end() != grassGraph.outputs.find( "ambientOcclusion" ) );
        ASSERT_TRUE( Evaluate( grassGraph, "roughness", context, out, width ) && NearTo( out[ 0 ], 0.0f ) );

        // Rock: the switch takes LayerNotUsed, roughness 0.7; the height from the layer coordinates: texCoord 1 in metres = 4 and 8,
        // quads of 2 m: 2 and 4, scale 8: 0.25 along u
        CUnrealMaterialLowering rock( material );
        MATERIAL::CMaterialGraph rockGraph;
        const CUnrealLandscapeMaterialReader::SLayerSurface rockLayer = MakeLayer( "Rock", "HeightBlend", 20, 1, 0.5f, 0.0f, true );
        ASSERT_TRUE( rock.LowerLandscapeLayer( rockGraph, rockLayer, quadSize ) );
        context.uv[ 1 ][ 0 ] = 4.0f; context.uv[ 1 ][ 1 ] = 8.0f;
        ASSERT_TRUE( Evaluate( rockGraph, "baseColor", context, out, width ) && NearTo( out[ 0 ], 0.0f ) && NearTo( out[ 1 ], 1.0f ) && NearTo( out[ 2 ], 0.0f ) );
        ASSERT_TRUE( Evaluate( rockGraph, "roughness", context, out, width ) && NearTo( out[ 0 ], 0.7f ) );
        ASSERT_TRUE( Evaluate( rockGraph, "layerHeight", context, out, width ) && 1 == width && NearTo( out[ 0 ], 0.25f ) );
        ASSERT_TRUE( rock.GetLandscapeDropped().empty() );

        // the coordinates are the layer coordinates when the layer has the repeats and the rotation of the node: texCoord 0
        CUnrealMaterialLowering same( material );
        MATERIAL::CMaterialGraph sameGraph;
        const CUnrealLandscapeMaterialReader::SLayerSurface sameLayer = MakeLayer( "Rock", "HeightBlend", 20, 1, 0.125f, 0.0f, true );
        ASSERT_TRUE( same.LowerLandscapeLayer( sameGraph, sameLayer, quadSize ) );
        context.uv[ 0 ][ 0 ] = 0.3f; context.uv[ 0 ][ 1 ] = 0.9f;
        ASSERT_TRUE( Evaluate( sameGraph, "layerHeight", context, out, width ) && NearTo( out[ 0 ], 0.3f ) );

        // Mud: its sample is 1
        CUnrealMaterialLowering mudLowering( material );
        MATERIAL::CMaterialGraph mudGraph;
        const CUnrealLandscapeMaterialReader::SLayerSurface mudLayer = MakeLayer( "Mud", "WeightBlend", 20, 2, 0.125f, 0.0f, false );
        ASSERT_TRUE( mudLowering.LowerLandscapeLayer( mudGraph, mudLayer, quadSize ) );
        ASSERT_TRUE( Evaluate( mudGraph, "baseColor", context, out, width ) && NearTo( out[ 0 ], 0.6f ) && NearTo( out[ 1 ], 0.5f ) && NearTo( out[ 2 ], 0.4f ) );

        // a layer the blend does not have is zero
        CUnrealMaterialLowering none( material );
        MATERIAL::CMaterialGraph noneGraph;
        ASSERT_TRUE( none.LowerLandscapeLayer( noneGraph, MakeLayer( "Snow", "WeightBlend", 20, 3, 0.125f, 0.0f, false ), quadSize ) );
        ASSERT_TRUE( Evaluate( noneGraph, "baseColor", context, out, width ) && NearTo( out[ 0 ], 0.0f ) && NearTo( out[ 1 ], 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape layer lowering: a rotation that is not the layer's and other mappings are named, the inputs without a terrain output are named" )
    try
    {
        const char* const names[] = { "Rock" };
        const char* const types[] = { "LB_HeightBlend" };
        const Float32 quadSize[ 2 ] = { 100.0f, 100.0f };
        const struct { const char* property; Float32 number; const char* text; const char* expected; } cases[] = {
            { "MappingRotation", 20.0f, GUCEF_NULL, "rotation" },
            { "MappingType", 0.0f, "TCMT_XZ", "TCMT_XZ" },
            { "CustomUVType", 0.0f, "LCCT_CustomUV1", "LCCT_CustomUV1" } };
        for ( size_t c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& g = material.graph;
            SetOutput( g, "BaseColor", 20 );
            TNode& blend = AddBlend( g, 20, names, types, 1 );
            Connect( blend, "Layers[0].LayerInput", 2 );
            TNode& sample = AddExpression( g, 2, "Add" );
            Connect( sample, "A", 3 );
            TNode& coords = AddExpression( g, 3, "LandscapeLayerCoords" );
            SetProperty( coords, "MappingScale", CORE::CVariant( 8.0f ) );
            if ( GUCEF_NULL != cases[ c ].text )
                SetProperty( coords, cases[ c ].property, CORE::CVariant( CORE::CString( cases[ c ].text ) ) );
            else
                SetProperty( coords, cases[ c ].property, CORE::CVariant( cases[ c ].number ) );
            CUnrealMaterialLowering lowering( material );
            MATERIAL::CMaterialGraph graph;
            ASSERT_TRUE( !lowering.LowerLandscapeLayer( graph, MakeLayer( "Rock", "WeightBlend", 20, 0, 0.5f, 0.0f, false ), quadSize ) );
            bool named = false;
            for ( CORE::CString::StringSet::const_iterator u = lowering.GetUnsupported().begin(); u != lowering.GetUnsupported().end(); ++u )
                named = named || (*u).HasSubstr( cases[ c ].expected ) >= 0;
            ASSERT_TRUE( named );
        }

        // emissive and an opacity mask other than the visibility mask have no output on the terrain layer, the visibility mask is the holes
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        SetOutput( g, "EmissiveColor", 4 );
        SetOutput( g, "OpacityMask", 5 );
        TNode& blend = AddBlend( g, 20, names, types, 1 );
        Connect( blend, "Layers[0].LayerInput", 2 );
        SetConstant3( AddExpression( g, 2, "Constant3Vector" ), 0.5f, 0.5f, 0.5f );
        SetConstant3( AddExpression( g, 4, "Constant3Vector" ), 1.0f, 1.0f, 1.0f );
        AddExpression( g, 5, "LandscapeVisibilityMask" );
        CUnrealMaterialLowering lowering( material );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( lowering.LowerLandscapeLayer( graph, MakeLayer( "Rock", "WeightBlend", 20, 0, 0.5f, 0.0f, false ), quadSize ) );
        ASSERT_TRUE( 1 == lowering.GetLandscapeDropped().size() && (*lowering.GetLandscapeDropped().begin()).HasSubstr( "EmissiveColor" ) >= 0 );

        // a height input of a layer blend that is not a node of the material (a material function) is named, the graph is made without height
        CUnrealLandscapeMaterialReader::SLayerSurface insideFunction = MakeLayer( "Rock", "HeightBlend", -1, 0, 0.5f, 0.0f, true );
        CUnrealMaterialLowering inFunction( material );
        MATERIAL::CMaterialGraph functionGraph;
        ASSERT_TRUE( inFunction.LowerLandscapeLayer( functionGraph, insideFunction, quadSize ) );
        ASSERT_TRUE( functionGraph.outputs.end() == functionGraph.outputs.find( "layerHeight" ) && 2 == inFunction.GetLandscapeDropped().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape layer lowering: the pan of the layer coordinates is added to the coordinates of the layer by the difference with the pan the layer already has" )
    try
    {
        const char* const names[] = { "Rock" };
        const char* const types[] = { "LB_HeightBlend" };
        const Float32 quadSize[ 2 ] = { 200.0f, 200.0f };
        const struct { Float32 nodePan[ 2 ]; Float32 layerPan[ 2 ]; Float32 layerRepeats; Float32 expected; } cases[] = {
            { { 0.25f, 0.5f }, { 0.0f, 0.0f }, 0.125f, 0.3f + 0.25f },      // the layer has no pan: all of it is added to texCoord 0
            { { 0.25f, 0.5f }, { 0.25f, 0.5f }, 0.125f, 0.3f },             // the layer has the pan in its offset: nothing is added
            { { 0.75f, 0.0f }, { 0.25f, 0.0f }, 0.125f, 0.3f + 0.5f },      // the difference
            { { 0.0f, 0.0f }, { 0.25f, 0.0f }, 0.125f, 0.3f - 0.25f },      // the layer has a pan the node does not: taken off
            { { 0.5f, 0.0f }, { 0.0f, 0.0f }, 0.5f, 0.25f + 0.5f } };       // other repeats than the layer: the position of texCoord 1 scaled, plus the whole pan
        for ( size_t c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& g = material.graph;
            SetOutput( g, "BaseColor", 20 );
            TNode& blend = AddBlend( g, 20, names, types, 1 );
            Connect( blend, "Layers[0].LayerInput", 2 );
            SetConstant3( AddExpression( g, 2, "Constant3Vector" ), 0.5f, 0.5f, 0.5f );
            TNode& coords = AddExpression( g, 12, "LandscapeLayerCoords" );
            SetProperty( coords, "MappingScale", CORE::CVariant( 8.0f ) );
            SetProperty( coords, "MappingPanU", CORE::CVariant( cases[ c ].nodePan[ 0 ] ) );
            SetProperty( coords, "MappingPanV", CORE::CVariant( cases[ c ].nodePan[ 1 ] ) );
            ConnectMasked( blend, "Layers[0].HeightInput", 12, 0 );
            CUnrealMaterialLowering lowering( material );
            MATERIAL::CMaterialGraph graph;
            CUnrealLandscapeMaterialReader::SLayerSurface layer = MakeLayer( "Rock", "HeightBlend", 20, 0, cases[ c ].layerRepeats, 0.0f, true );
            layer.pan[ 0 ] = cases[ c ].layerPan[ 0 ];
            layer.pan[ 1 ] = cases[ c ].layerPan[ 1 ];
            ASSERT_TRUE( lowering.LowerLandscapeLayer( graph, layer, quadSize ) );
            ASSERT_TRUE( lowering.GetUnsupported().empty() );
            MATERIAL::CMaterialGraphEvaluator::SContext context;
            context.uv[ 0 ][ 0 ] = 0.3f; context.uv[ 0 ][ 1 ] = 0.9f;
            context.uv[ 1 ][ 0 ] = 4.0f; context.uv[ 1 ][ 1 ] = 8.0f;
            Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            UInt32 width = 0;
            ASSERT_TRUE( Evaluate( graph, "layerHeight", context, out, width ) && 1 == width && NearTo( out[ 0 ], cases[ c ].expected ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape material: MappingPanU and MappingPanV are the pan of the layer, scaled by a multiplication after them; a constant added to the coordinates is kept apart from it" )
    try
    {
        CUnrealResolvedMaterial material;
        CUnrealMaterialGraph& g = material.graph;
        SetOutput( g, "BaseColor", 20 );
        const char* const names[] = { "Grass", "Rock", "Mud" };
        const char* const types[] = { "LB_WeightBlend", "LB_WeightBlend", "LB_WeightBlend" };
        TNode& blend = AddBlend( g, 20, names, types, 3 );
        Connect( blend, "Layers[0].LayerInput", 2 );
        Connect( blend, "Layers[1].LayerInput", 3 );
        Connect( blend, "Layers[2].LayerInput", 4 );
        // Grass: layer coordinates of scale 8 with a pan
        TNode& grass = AddExpression( g, 2, "TextureSample" );
        grass.properties.AddChild( "Texture" )->SetAttribute( "path", CORE::CString( "/Game/T_Grass_D" ) );
        Connect( grass, "Coordinates", 5 );
        TNode& grassCoords = AddExpression( g, 5, "LandscapeLayerCoords" );
        SetProperty( grassCoords, "MappingScale", CORE::CVariant( 8.0f ) );
        SetProperty( grassCoords, "MappingPanU", CORE::CVariant( 0.25f ) );
        SetProperty( grassCoords, "MappingPanV", CORE::CVariant( -0.5f ) );
        // Rock: the layer coordinates with a pan, plus a constant of 0.5, times 2
        TNode& rock = AddExpression( g, 3, "TextureSample" );
        rock.properties.AddChild( "Texture" )->SetAttribute( "path", CORE::CString( "/Game/T_Rock_D" ) );
        Connect( rock, "Coordinates", 6 );
        TNode& times = AddExpression( g, 6, "Multiply" );
        Connect( times, "A", 7 );
        SetProperty( times, "ConstB", CORE::CVariant( 2.0f ) );
        TNode& plus = AddExpression( g, 7, "Add" );
        Connect( plus, "A", 8 );
        SetProperty( plus, "ConstB", CORE::CVariant( 0.5f ) );
        TNode& rockCoords = AddExpression( g, 8, "LandscapeLayerCoords" );
        SetProperty( rockCoords, "MappingScale", CORE::CVariant( 4.0f ) );
        SetProperty( rockCoords, "MappingPanU", CORE::CVariant( 0.125f ) );
        // Mud: without a pan
        TNode& mud = AddExpression( g, 4, "TextureSample" );
        mud.properties.AddChild( "Texture" )->SetAttribute( "path", CORE::CString( "/Game/T_Mud_D" ) );
        Connect( mud, "Coordinates", 9 );
        TNode& mudCoords = AddExpression( g, 9, "LandscapeLayerCoords" );
        SetProperty( mudCoords, "MappingScale", CORE::CVariant( 8.0f ) );

        CUnrealLandscapeMaterialReader::TLayerSurfaceVector layers;
        CORE::CString::StringVector notes;
        CORE::CString error;
        ASSERT_TRUE( CUnrealLandscapeMaterialReader::ReadGraph( material, layers, notes, error ) );
        ASSERT_TRUE( 3 == layers.size() );
        if ( 3 != layers.size() )
            throw std::exception();
        ASSERT_TRUE( 0.125f == layers[ 0 ].uvPerQuad[ 0 ] && 0.25f == layers[ 0 ].pan[ 0 ] && -0.5f == layers[ 0 ].pan[ 1 ] && 0.0f == layers[ 0 ].addPan[ 0 ] && 0.0f == layers[ 0 ].addPan[ 1 ] );
        // ( coordinates( scale 4, pan 0.125 ) + 0.5 ) * 2: the repeats 0.5, the pan 0.25 and the added constant 1.0 (the evaluator applies the constant, not the pan)
        ASSERT_TRUE( 0.5f == layers[ 1 ].uvPerQuad[ 0 ] && 0.25f == layers[ 1 ].pan[ 0 ] && 0.0f == layers[ 1 ].pan[ 1 ] && 1.0f == layers[ 1 ].addPan[ 0 ] && 1.0f == layers[ 1 ].addPan[ 1 ] );
        ASSERT_TRUE( 0.0f == layers[ 2 ].pan[ 0 ] && 0.0f == layers[ 2 ].pan[ 1 ] && 0.0f == layers[ 2 ].addPan[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
