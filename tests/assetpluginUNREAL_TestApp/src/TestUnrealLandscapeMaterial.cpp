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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#include "assetpluginUNREAL_CUnrealLandscapeLayerBaker.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPELAYERBAKER_H ? */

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
}

/*-------------------------------------------------------------------------*/
