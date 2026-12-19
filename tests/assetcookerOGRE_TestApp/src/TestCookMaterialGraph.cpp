/*
 *  assetcookerOGRE_TestApp: Tests of the cook of material graphs: the .gupmatgraph files, the script keys of the states of pluginglueOGRE, decal materials and wind sources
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

#include "Ogre.h"
#include "OgreRTShaderSystem.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "AssetConverterLib_CMaterialGraphExporter.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_COgreShaderExtensions.h"
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "pluginglueOGRE_CTransformSubRenderState.h"
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#include "gucefMATERIAL_CMaterialGraph.h"
#include "gucefMATERIAL_CMaterialParameterCollection.h"

#include "TestCookerSupport.h"
#include "TestCookMaterialGraph.h"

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

typedef GUCEF::vector< Int32 > TIds;
typedef PLUGINGLUE::OGRE::CMaterialGraphCompiler TCompiler;

const char* const AssetPath = "Materials/Gfx.fbx";
const char* const PassPrefix = "materials_gfx_";

Int32
Op( CAssetMaterialGraph& graph, const char* op, const TIds& in, const char* attribute = GUCEF_NULL, const CORE::CVariant& value = CORE::CVariant() )
{
    CORE::CDataNode attributes;
    if ( GUCEF_NULL != attribute )
        attributes.SetAttribute( attribute, value );
    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    const UInt32 width = CAssetMaterialGraph::WidthOf( op, widths, attributes );
    return 0 == width ? -1 : graph.AddNode( op, in, width, &attributes );
}

TIds Ids( Int32 a ) { return TIds( 1, a ); }
TIds Ids( Int32 a, Int32 b ) { TIds ids( 1, a ); ids.push_back( b ); return ids; }

/** The graph of a wind: the offset of the position is sin( time ) times the parameter "amplitude" (a float3, up by default) */
CAssetMaterialGraph
MakeWindGraph( void )
{
    CAssetMaterialGraph graph;
    graph.name = "Sway";
    graph.source = "unreal";
    const Float32 amplitude[ 3 ] = { 0.0f, 0.0f, 1.0f };
    graph.AddParameter( "amplitude", "float3", amplitude, 3 );
    const Int32 time = Op( graph, "time", TIds() );
    const Int32 wave = Op( graph, "sin", Ids( time ) );
    graph.outputs[ "worldPositionOffset" ] = Op( graph, "mul", Ids( wave, graph.AddParameterNode( "amplitude" ) ) );
    return graph;
}

/**
 *  A surface graph: the base colour is the texture "albedo", the roughness the parameter "rough", the metallic an entry of the
 *  collection "Weather" and the ambient occlusion the strength of the wind collection
 */
CAssetMaterialGraph
MakeSurfaceGraph( const char* name, const char* model, const char* blend, bool isTwoSided )
{
    CAssetMaterialGraph graph;
    graph.name = name;
    graph.source = "unreal";
    graph.shadingModel = model;
    graph.blend = blend;
    graph.twoSided = isTwoSided;
    graph.AddTexture( "albedo", "2d", true );
    const Float32 rough = 0.4f;
    graph.AddParameter( "rough", "float", &rough, 1 );
    const Int32 uv = Op( graph, "texCoord", TIds(), "set", 0 );
    const Int32 sampled = Op( graph, "sample2d", Ids( graph.AddTextureNode( "albedo" ), uv ) );
    graph.outputs[ "baseColor" ] = Op( graph, "swizzle", Ids( sampled ), "mask", "xyz" );
    graph.outputs[ "roughness" ] = graph.AddParameterNode( "rough" );
    graph.outputs[ "metallic" ] = graph.AddCollectionNode( graph.AddCollection( "Weather", "wetness", "float" ) );
    graph.outputs[ "ambientOcclusion" ] = graph.AddCollectionNode( graph.AddCollection( "gucef:wind", "strength", "float" ) );
    return graph;
}

UInt32
AddTexture( CAssetScene& scene, const CORE::CString& caseFolder, const CORE::CString& name )
{
    WriteTestPng( "work/" + caseFolder + "/src/tex/" + name + ".png", 4, 4, 200, 120, 60, 255 );
    CAssetTexture texture;
    texture.name = name;
    texture.sources.push_back( "work/" + caseFolder + "/src/tex/" + name + ".png" );
    texture.usage = TEXTUREUSAGE_COLOUR;
    scene.textures.push_back( texture );
    return (UInt32) scene.textures.size() - 1;
}

/** A material with a submesh of a quad on the mesh of the scene; 'graph' (when not NULL) is the graph of the material, 'texture' the scene texture of its graph texture "albedo" */
UInt32
AddMaterial( CAssetScene& scene, const char* name, const CAssetMaterialGraph* graph, Int32 texture )
{
    CAssetMaterial material;
    material.name = name;
    scene.materials.push_back( material );
    const UInt32 index = (UInt32) scene.materials.size() - 1;
    if ( scene.meshes.empty() )
    {
        CAssetMesh mesh;
        mesh.name = "Quad";
        scene.meshes.push_back( mesh );
        scene.nodes[ scene.AddNode( "Prop" ) ].mesh = 0;
    }
    CAssetSubMesh subMesh;
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        subMesh.positions.push_back( corners[ v ][ 0 ] + (Float32) index ); subMesh.positions.push_back( corners[ v ][ 1 ] ); subMesh.positions.push_back( 0.0f );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        subMesh.uvSets[ 0 ].push_back( corners[ v ][ 0 ] * 0.5f + 0.5f ); subMesh.uvSets[ 0 ].push_back( 0.5f - corners[ v ][ 1 ] * 0.5f );
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
    subMesh.materialIndex = (Int32) index;
    scene.meshes[ 0 ].subMeshes.push_back( subMesh );
    if ( GUCEF_NULL != graph )
    {
        scene.SetMaterialGraph( index, *graph );
        CORE::CDataNode* extension = scene.materials[ index ].extensions.FindChild( "GUCEF_material_graph" );
        if ( texture >= 0 )
        {
            CORE::CDataNode* list = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", "albedo" );
            entry->SetAttribute( "texture", texture );
        }
    }
    return index;
}

/** The value of a parameter of the instance of the material */
void
SetInstanceValue( CAssetScene& scene, UInt32 material, const char* name, const Float32* values, UInt32 count )
{
    CORE::CDataNode* extension = scene.materials[ material ].extensions.FindChild( "GUCEF_material_graph" );
    CORE::CDataNode* parameters = extension->FindChild( "parameters" );
    if ( GUCEF_NULL == parameters )
        parameters = extension->AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode::TVariantVector list;
    for ( UInt32 i=0; i<count; ++i )
        list.push_back( CORE::CVariant( values[ i ] ) );
    parameters->SetValuesOfChildByName( name, list );
}

/** Writes the graph files as the pipeline does, then makes the intermediate and cooks it */
bool
CookGraphScene( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty )
{
    CConversionReport exportReport;
    exportReport.SelectAsset( AssetPath );
    if ( !CMaterialGraphExporter::Export( scene, "work/" + caseFolder + "/inter", AssetPath, exportReport ) )
        return false;
    CCookSettings settings;
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, AssetPath, asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

CORE::CString
GetScriptPath( const CORE::CString& caseFolder )
{
    return GetProfileDir( caseFolder ) + "/pack/Materials/Gfx/Gfx.material";
}

/** The resource name of the graph of 'keyword' in the block of the material 'materialName' of the script text; empty for none */
CORE::CString
GetGraphResource( const CORE::CString& script, const CORE::CString& materialName, const char* keyword )
{
    const CORE::CString text = "\n" + script;
    const Int32 start = text.HasSubstr( "\nmaterial \"" + materialName + "\"" );
    if ( start < 0 )
        return CORE::CString::Empty;
    const CORE::CString block = text.SubstrFromRange( (UInt32) start + 1, text.Length() );
    const Int32 key = block.HasSubstr( CORE::CString( keyword ) + " graph \"" );
    const Int32 other = block.HasSubstr( "\nmaterial \"" );
    if ( key < 0 || ( other >= 0 && key > other ) )
        return CORE::CString::Empty;
    const CORE::CString rest = block.SubstrFromRange( (UInt32) key + (UInt32) CORE::CString( keyword ).Length() + 8, block.Length() );
    return rest.ParseElements( '"', false )[ 0 ];
}

bool
Has( const CORE::CString& text, const CORE::CString& part )
{
    return text.HasSubstr( part ) >= 0;
}

/** Whether 'text' has the part in the block of the material, which ends at the next material of the script */
bool
BlockHas( const CORE::CString& script, const CORE::CString& materialName, const CORE::CString& part )
{
    // the line break in front: "shadow_caster_material" ends in the same word
    const CORE::CString text = "\n" + script;
    const Int32 start = text.HasSubstr( "\nmaterial \"" + materialName + "\"\n" );
    if ( start < 0 )
        return false;
    CORE::CString block = text.SubstrFromRange( (UInt32) start + 1, text.Length() );
    const Int32 other = block.HasSubstr( "\nmaterial \"" );
    if ( other >= 0 )
        block = block.SubstrFromRange( 0, (UInt32) other );
    return Has( block, part );
}

/** Whether the texture unit of the material block has the part: the text from 'texture_unit "<unit>"' to the closing brace of the unit */
bool
UnitHas( const CORE::CString& script, const CORE::CString& materialName, const CORE::CString& unit, const CORE::CString& part )
{
    const CORE::CString text = "\n" + script;
    const Int32 start = text.HasSubstr( "\nmaterial \"" + materialName + "\"\n" );
    if ( start < 0 )
        return false;
    const CORE::CString block = text.SubstrFromRange( (UInt32) start + 1, text.Length() );
    const Int32 unitStart = block.HasSubstr( "texture_unit \"" + unit + "\"\n" );
    if ( unitStart < 0 )
        return false;
    CORE::CString unitText = block.SubstrFromRange( (UInt32) unitStart, block.Length() );
    const Int32 end = unitText.HasSubstr( "}" );
    if ( end >= 0 )
        unitText = unitText.SubstrFromRange( 0, (UInt32) end );
    return Has( unitText, part );
}

bool
LoadCookedGraph( const CORE::CString& vfsPath, MATERIAL::CMaterialGraph& graph )
{
    CORE::CDataNode document;
    return CDataFileCodec::Load( vfsPath, document ) && graph.Deserialize( document );
}

Ogre::RTShader::SubRenderState*
GetState( const char* group, const CORE::CString& material, const Ogre::String& type )
{
    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( ( CORE::CString( PassPrefix ) + material.Lowercase() ).STL_String(), group );
    if ( !found )
        return GUCEF_NULL;
    Ogre::RTShader::RenderState* state = Ogre::RTShader::ShaderGenerator::getSingleton().getRenderState( Ogre::MSN_SHADERGEN, *found, 0 );
    if ( GUCEF_NULL == state )
        return GUCEF_NULL;
    const Ogre::RTShader::SubRenderStateList& list = state->getSubRenderStates();
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ]->getType() == type )
            return list[ i ];
    return GUCEF_NULL;
}

Ogre::Pass*
GetPass( const char* group, const CORE::CString& material )
{
    Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( ( CORE::CString( PassPrefix ) + material.Lowercase() ).STL_String(), group );
    if ( !found || 0 == found->getNumTechniques() || 0 == found->getTechnique( 0 )->getNumPasses() )
        return GUCEF_NULL;
    return found->getTechnique( 0 )->getPass( 0 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookMaterialGraphTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.MaterialGraph" );

    static const char* const Group = "CookerMaterialGraph";
    CORE::CString script;
    CORE::CString windResource;
    CORE::CString litResource;

    GUCEF_TESTFW_TESTCASE( "Material graph: a wind graph and a surface graph are cooked as .gupmatgraph files with the cooked texture names, the script has the keys of the states of pluginglueOGRE and the files compile with the compiler of the runtime" )
    try
    {
        MakeWorkFolder( "mg_json" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_json", "albedo" );
        const CAssetMaterialGraph wind = MakeWindGraph();
        const CAssetMaterialGraph lit = MakeSurfaceGraph( "Lit", "defaultLit", "opaque", false );
        const UInt32 sway = AddMaterial( scene, "Sway", &wind, -1 );
        const UInt32 surface = AddMaterial( scene, "Lit", &lit, (Int32) albedo );
        const Float32 amplitude[ 3 ] = { 0.0f, 0.0f, 2.0f };
        SetInstanceValue( scene, sway, "amplitude", amplitude, 3 );
        const Float32 rough = 0.9f;
        SetInstanceValue( scene, surface, "rough", &rough, 1 );
        scene.materials[ sway ].extensions.FindChild( "GUCEF_material_graph" )->SetAttribute( "windDisableDistance", 25.0f );
        scene.materials[ sway ].extensions.FindChild( "GUCEF_material_graph" )->SetAttribute( "ditheredLodTransition", true );
        scene.parameterCollections.resize( 1 );
        scene.parameterCollections[ 0 ].name = "Weather";
        scene.parameterCollections[ 0 ].SetScalar( "wetness", 0.75f );

        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_json", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        script = ReadVfsText( GetScriptPath( "mg_json" ) );
        windResource = GetGraphResource( script, "materials_gfx_sway", "gucef_transform" );
        litResource = GetGraphResource( script, "materials_gfx_lit", "gucef_transform" );
        ASSERT_TRUE( Has( windResource, ".gupmatgraph.json" ) && Has( litResource, ".gupmatgraph.json" ) && windResource != litResource );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "mg_json" ) + "/" + windResource ) && VfsFileExists( GetProfileDir( "mg_json" ) + "/" + litResource ) );

        // the wind graph: the transform state only, the plain pass stays, the instance value and the settings of the material
        ASSERT_TRUE( BlockHas( script, "materials_gfx_sway", "graph_param \"amplitude=0 0 2\"" ) );
        ASSERT_TRUE( BlockHas( script, "materials_gfx_sway", "wind_disable 25" ) && BlockHas( script, "materials_gfx_sway", "lod_dither true" ) );
        ASSERT_TRUE( BlockHas( script, "materials_gfx_sway", "lighting_stage metal_roughness" ) );
        ASSERT_FALSE( BlockHas( script, "materials_gfx_sway", "gucef_material_graph" ) );
        // the surface graph: all three states, the lighting of the graph and no metal-roughness stage
        ASSERT_TRUE( BlockHas( script, "materials_gfx_lit", "gucef_material_graph \"" + litResource + "\"" ) );
        ASSERT_TRUE( BlockHas( script, "materials_gfx_lit", "gucef_material_param \"rough\" 0.9" ) );
        ASSERT_TRUE( BlockHas( script, "materials_gfx_lit", "gucef_lighting defaultLit" ) );
        ASSERT_FALSE( BlockHas( script, "materials_gfx_lit", "metal_roughness" ) );
        ASSERT_TRUE( BlockHas( script, "materials_gfx_lit", "texture_unit \"albedo\"" ) );
        ASSERT_FALSE( BlockHas( script, "materials_gfx_lit", " gamma" ) );

        // the files: valid graphs that the compiler of the runtime takes, the texture named by its cooked resource, the collection by its file
        MATERIAL::CMaterialGraph windGraph;
        MATERIAL::CMaterialGraph litGraph;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_json" ) + "/" + windResource, windGraph ) && LoadCookedGraph( GetProfileDir( "mg_json" ) + "/" + litResource, litGraph ) );
        CORE::CString problem;
        CORE::CString text;
        ASSERT_TRUE( windGraph.Validate( problem ) && litGraph.Validate( problem ) );
        ASSERT_TRUE( TCompiler::CompileToText( windGraph, MATERIAL::CMaterialGraph::STAGE_VERTEX, text, problem ) && Has( text, "worldPositionOffset" ) );
        ASSERT_TRUE( TCompiler::CompileToText( litGraph, MATERIAL::CMaterialGraph::STAGE_PIXEL, text, problem ) );
        const CORE::CDataNode* texture = litGraph.textures.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != texture && Has( texture->GetAttributeValueOrChildValueByName( "default" ).AsString(), "albedo" ) );
        const CORE::CDataNode* weather = litGraph.collections.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != weather && Has( weather->GetAttributeValueOrChildValueByName( "collection" ).AsString(), ".gupmpc.json" ) );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "mg_json" ) + "/" + weather->GetAttributeValueOrChildValueByName( "collection" ).AsString() ) );
        CORE::CDataNode mpcDocument;
        MATERIAL::CMaterialParameterCollection collection;
        Float32 wetness = 0.0f;
        ASSERT_TRUE( CDataFileCodec::Load( GetProfileDir( "mg_json" ) + "/" + weather->GetAttributeValueOrChildValueByName( "collection" ).AsString(), mpcDocument ) &&
                     collection.Deserialize( mpcDocument ) && collection.GetScalar( "wetness", wetness ) && Near( 0.75f, wetness ) );
        // the reserved wind collection keeps its name: the runtime publishes it
        const CORE::CDataNode* windEntry = GUCEF_NULL != weather ? weather->GetNext() : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != windEntry && "gucef:wind" == windEntry->GetAttributeValueOrChildValueByName( "collection" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a graph texture without an address takes the wrap modes of its texture, one with an address (the sampler of the material) takes that address; both are bound to the same cooked texture" )
    try
    {
        MakeWorkFolder( "mg_address" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_address", "albedo" );
        scene.textures[ albedo ].wrapS = IMAGE::WRAPMODE_MIRROR;
        scene.textures[ albedo ].wrapT = IMAGE::WRAPMODE_CLAMP;
        CAssetMaterialGraph graph = MakeSurfaceGraph( "Clamped", "defaultLit", "opaque", false );
        graph.AddTexture( "albedo#clamp", "2d", true );
        CORE::CString::StringVector clamp;
        clamp.push_back( "clamp" );
        clamp.push_back( "clamp" );
        graph.textures.GetLastChild()->SetValuesOfChildByName( "address", clamp );
        const Int32 uv = Op( graph, "texCoord", TIds(), "set", 0 );
        const Int32 clamped = Op( graph, "sample2d", Ids( graph.AddTextureNode( "albedo#clamp" ), uv ) );
        graph.outputs[ "emissive" ] = Op( graph, "swizzle", Ids( clamped ), "mask", "xyz" );
        const UInt32 material = AddMaterial( scene, "Clamped", &graph, (Int32) albedo );
        CORE::CDataNode* list = scene.materials[ material ].extensions.FindChild( "GUCEF_material_graph" )->FindChild( "textureBindings" );
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "name", "albedo#clamp" );
        entry->SetAttribute( "texture", (Int32) albedo );

        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_address", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_address" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_clamped", "albedo", "tex_address_mode mirror clamp" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_clamped", "albedo#clamp", "tex_address_mode clamp clamp" ) );
        const CORE::CString resource = GetGraphResource( text, "materials_gfx_clamped", "gucef_transform" );
        MATERIAL::CMaterialGraph cooked;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_address" ) + "/" + resource, cooked ) );
        CORE::CString problem;
        CORE::CString shader;
        ASSERT_TRUE( cooked.Validate( problem ) && TCompiler::CompileToText( cooked, MATERIAL::CMaterialGraph::STAGE_PIXEL, shader, problem ) );
        const CORE::CDataNode* first = cooked.textures.GetFirstChild();
        const CORE::CDataNode* second = GUCEF_NULL != first ? first->GetNext() : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != second && first->GetAttributeValueOrChildValueByName( "default" ).AsString() == second->GetAttributeValueOrChildValueByName( "default" ).AsString() );
        ASSERT_TRUE( Has( second->GetAttributeValueOrChildValueByName( "default" ).AsString(), "albedo" ) );

        // an address that is not two modes is a warning and the wrap modes of the texture stay
        CAssetScene odd;
        const UInt32 oddAlbedo = AddTexture( odd, "mg_address", "odd" );
        CAssetMaterialGraph oddGraph = MakeSurfaceGraph( "Odd", "defaultLit", "opaque", false );
        CORE::CString::StringVector one;
        one.push_back( "border" );
        oddGraph.textures.GetFirstChild()->SetValuesOfChildByName( "address", one );
        AddMaterial( odd, "Odd", &oddGraph, (Int32) oddAlbedo );
        CConversionReport oddReport;
        ASSERT_TRUE( CookGraphScene( "mg_address", odd, oddReport ) );
        ASSERT_TRUE( ReportHas( oddReport, REPORTITEM_WARNING, "does not have two modes" ) );
        ASSERT_FALSE( UnitHas( ReadVfsText( GetScriptPath( "mg_address" ) ), "materials_gfx_odd", "albedo", "tex_address_mode" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: Ogre reads the script, the states have the graph, the values of the instance, the wind and dither settings and the shading model; the runtime library loads the cooked files by their last extension" )
    try
    {
        ASSERT_TRUE( !script.IsNULLOrEmpty() );
        // the generator of the test setup has no sub render states of pluginglueOGRE: they are registered before the scripts are parsed
        ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() || PLUGINGLUE::OGRE::COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator::getSingleton() ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_json" ) ) );
        typedef PLUGINGLUE::OGRE::CTransformSubRenderState TTransform;
        typedef PLUGINGLUE::OGRE::CMaterialGraphSubRenderState TSurface;
        typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState TLighting;
        const TTransform* transform = static_cast< const TTransform* >( GetState( Group, "Sway", TTransform::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != transform );
        if ( GUCEF_NULL != transform )
        {
            ASSERT_TRUE( windResource == transform->GetGraph().c_str() && Near( 25.0f, transform->GetWindDisableDistance() ) && transform->IsLodDithered() );
            TTransform::TGraphParameterMap::const_iterator amplitude = transform->GetGraphParameters().find( "amplitude" );
            ASSERT_TRUE( amplitude != transform->GetGraphParameters().end() && 3 == (*amplitude).second.size() && Near( 2.0f, (*amplitude).second[ 2 ] ) );
        }
        const TSurface* surface = static_cast< const TSurface* >( GetState( Group, "Lit", TSurface::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != surface );
        if ( GUCEF_NULL != surface )
        {
            ASSERT_TRUE( litResource == surface->GetGraph().c_str() );
            TSurface::TGraphParameterMap::const_iterator rough = surface->GetGraphParameters().find( "rough" );
            ASSERT_TRUE( rough != surface->GetGraphParameters().end() && 1 == (*rough).second.size() && Near( 0.9f, (*rough).second[ 0 ] ) );
        }
        const TLighting* lighting = static_cast< const TLighting* >( GetState( Group, "Lit", TLighting::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != lighting && TLighting::SHADING_MODEL_DEFAULT_LIT == lighting->GetShadingModel() );
        ASSERT_TRUE( GUCEF_NULL != GetPass( Group, "Lit" ) && 1 == GetPass( Group, "Lit" )->getNumTextureUnitStates() && "albedo" == GetPass( Group, "Lit" )->getTextureUnitState( 0 )->getName() );

        CORE::CString problem;
        PLUGINGLUE::OGRE::CMaterialGraphLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary();
        ASSERT_TRUE( GUCEF_NULL != library.Get( windResource, problem, Group ) && GUCEF_NULL != library.Get( litResource, problem, Group ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    DropOgreGroup( Group );

    GUCEF_TESTFW_TESTCASE( "Material graph: the wind graph has a shadow caster material with the transform state; blend modes, two sidedness and shading models come from the graph; a graph the runtime refuses leaves the plain material and is reported" )
    try
    {
        MakeWorkFolder( "mg_blend" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_blend", "albedo" );
        const CAssetMaterialGraph wind = MakeWindGraph();
        CAssetMaterialGraph glass = MakeSurfaceGraph( "Glass", "defaultLit", "translucent", true );
        glass.translucencyLighting = "surfacePerPixel"; // the only lighting mode the runtime lights a translucent surface in
        const CAssetMaterialGraph glow = MakeSurfaceGraph( "Glow", "unlit", "additive", false );
        const CAssetMaterialGraph cloth = MakeSurfaceGraph( "Cloth", "cloth", "masked", false );
        const CAssetMaterialGraph coated = MakeSurfaceGraph( "Coat", "clearCoat", "opaque", false );
        AddMaterial( scene, "Sway", &wind, -1 );
        AddMaterial( scene, "Glass", &glass, (Int32) albedo );
        AddMaterial( scene, "Glow", &glow, (Int32) albedo );
        AddMaterial( scene, "Cloth", &cloth, (Int32) albedo );
        AddMaterial( scene, "Coat", &coated, (Int32) albedo );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_blend", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_blend" ) );

        ASSERT_TRUE( Has( text, "material \"materials_gfx_sway/caster\"" ) && BlockHas( text, "materials_gfx_sway", "shadow_caster_material \"materials_gfx_sway/caster\"" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_sway/caster", "gucef_transform graph \"" ) && BlockHas( text, "materials_gfx_sway/caster", "lighting off" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_glass", "scene_blend alpha_blend" ) && BlockHas( text, "materials_gfx_glass", "depth_write off" ) && BlockHas( text, "materials_gfx_glass", "cull_hardware none" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_glow", "scene_blend add" ) && BlockHas( text, "materials_gfx_glow", "gucef_lighting unlit" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_cloth", "gucef_lighting cloth" ) && !BlockHas( text, "materials_gfx_cloth", "depth_write off" ) );
        ASSERT_FALSE( BlockHas( text, "materials_gfx_coat", "gucef_material_graph" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_coat", "lighting_stage metal_roughness" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "clearCoat" ) );

        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_blend" ) ) );
        Ogre::Pass* glassPass = GetPass( Group, "Glass" );
        ASSERT_TRUE( GUCEF_NULL != glassPass && Ogre::SBF_SOURCE_ALPHA == glassPass->getSourceBlendFactor() && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == glassPass->getDestBlendFactor() );
        ASSERT_TRUE( GUCEF_NULL != glassPass && !glassPass->getDepthWriteEnabled() && Ogre::CULL_NONE == glassPass->getCullingMode() );
        Ogre::Pass* glowPass = GetPass( Group, "Glow" );
        ASSERT_TRUE( GUCEF_NULL != glowPass && Ogre::SBF_ONE == glowPass->getSourceBlendFactor() && Ogre::SBF_ONE == glowPass->getDestBlendFactor() );
        // the caster material is parsed with the transform state of the graph (the technique names it; Ogre resolves the name when the material loads)
        typedef PLUGINGLUE::OGRE::CTransformSubRenderState TTransform;
        const TTransform* casterTransform = static_cast< const TTransform* >( GetState( Group, "Sway/caster", TTransform::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != casterTransform && !casterTransform->GetGraph().empty() );
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the codec is the last extension: a binary data node codec gives .gupmatgraph.dnc files that the runtime library loads, a codec that is not registered is an error and the material keeps its plain pass" )
    try
    {
        MakeWorkFolder( "mg_dnc" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_dnc", "albedo" );
        const CAssetMaterialGraph lit = MakeSurfaceGraph( "Lit", "defaultLit", "opaque", false );
        AddMaterial( scene, "Lit", &lit, (Int32) albedo );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_dnc", scene, report, "dnc" ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_dnc" ) );
        const CORE::CString resource = GetGraphResource( text, "materials_gfx_lit", "gucef_transform" );
        ASSERT_TRUE( Has( resource, ".gupmatgraph.dnc" ) && VfsFileExists( GetProfileDir( "mg_dnc" ) + "/" + resource ) );
        MATERIAL::CMaterialGraph graph;
        CORE::CString problem;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_dnc" ) + "/" + resource, graph ) && graph.Validate( problem ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_dnc" ) ) );
        ASSERT_TRUE( GUCEF_NULL != PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialGraphLibrary().Get( resource, problem, Group ) );
        DropOgreGroup( Group );

        MakeWorkFolder( "mg_nocodec" );
        CAssetScene other;
        const UInt32 otherAlbedo = AddTexture( other, "mg_nocodec", "albedo" );
        AddMaterial( other, "Lit", &lit, (Int32) otherAlbedo );
        CConversionReport refused;
        CookGraphScene( "mg_nocodec", other, refused, "nosuchcodec" );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_ERROR, "\"nosuchcodec\" of the setting dataCodec is not registered" ) );
        ASSERT_TRUE( !VfsFileExists( GetScriptPath( "mg_nocodec" ) ) || !BlockHas( ReadVfsText( GetScriptPath( "mg_nocodec" ) ), "materials_gfx_lit", "gucef_material_graph" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decal materials: translucent, alpha composite, stain and emissive decals get the blend, the depth write, the depth function and the depth bias that CDecalBuilder expects; a surface material has none of them" )
    try
    {
        MakeWorkFolder( "mg_decal" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_decal", "albedo" );
        const char* const names[ 5 ] = { "Paint", "Composite", "Stain", "Glowing", "Wall" };
        const CAssetMaterial::EDecalBlend blends[ 4 ] = { CAssetMaterial::DECALBLEND_TRANSLUCENT, CAssetMaterial::DECALBLEND_ALPHACOMPOSITE, CAssetMaterial::DECALBLEND_STAIN, CAssetMaterial::DECALBLEND_EMISSIVE };
        for ( UInt32 m=0; m<5; ++m )
        {
            const UInt32 index = AddMaterial( scene, names[ m ], GUCEF_NULL, -1 );
            scene.materials[ index ].baseColorTexture = CAssetTextureReference( (Int32) albedo );
            if ( m < 4 )
            {
                scene.materials[ index ].domain = CAssetMaterial::DOMAIN_DECAL;
                scene.materials[ index ].decalBlend = blends[ m ];
            }
        }
        scene.materials[ 3 ].emissiveFactor[ 0 ] = 2.0f;
        CConversionReport report;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "mg_decal", AssetPath, asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "mg_decal", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_decal" ) );
        for ( UInt32 m=0; m<4; ++m )
        {
            const CORE::CString name = CORE::CString( PassPrefix ) + CORE::CString( names[ m ] ).Lowercase();
            ASSERT_TRUE( BlockHas( text, name, "depth_write off" ) && BlockHas( text, name, "depth_func less_equal" ) && BlockHas( text, name, "depth_bias 1 1" ) );
        }
        ASSERT_FALSE( BlockHas( text, "materials_gfx_wall", "depth_bias" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_stain", "scene_blend dest_colour zero" ) && BlockHas( text, "materials_gfx_stain", "lighting off" ) );

        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_decal" ) ) );
        Ogre::Pass* paint = GetPass( Group, "Paint" );
        ASSERT_TRUE( GUCEF_NULL != paint && Ogre::SBF_SOURCE_ALPHA == paint->getSourceBlendFactor() && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == paint->getDestBlendFactor() );
        ASSERT_TRUE( GUCEF_NULL != paint && !paint->getDepthWriteEnabled() && Ogre::CMPF_LESS_EQUAL == paint->getDepthFunction() && Near( 1.0f, paint->getDepthBiasConstant() ) && Near( 1.0f, paint->getDepthBiasSlopeScale() ) );
        Ogre::Pass* composite = GetPass( Group, "Composite" );
        ASSERT_TRUE( GUCEF_NULL != composite && Ogre::SBF_ONE == composite->getSourceBlendFactor() && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == composite->getDestBlendFactor() );
        Ogre::Pass* stain = GetPass( Group, "Stain" );
        ASSERT_TRUE( GUCEF_NULL != stain && Ogre::SBF_DEST_COLOUR == stain->getSourceBlendFactor() && Ogre::SBF_ZERO == stain->getDestBlendFactor() && !stain->getLightingEnabled() );
        ASSERT_TRUE( GUCEF_NULL != stain && 2 == stain->getNumTextureUnitStates() );
        if ( GUCEF_NULL != stain && 2 == stain->getNumTextureUnitStates() )
        {
            ASSERT_TRUE( Ogre::LBX_BLEND_TEXTURE_ALPHA == stain->getTextureUnitState( 0 )->getColourBlendMode().operation );
            ASSERT_TRUE( Ogre::LBX_BLEND_DIFFUSE_ALPHA == stain->getTextureUnitState( 1 )->getColourBlendMode().operation );
        }
        Ogre::Pass* glowing = GetPass( Group, "Glowing" );
        ASSERT_TRUE( GUCEF_NULL != glowing && Ogre::SBF_SOURCE_ALPHA == glowing->getSourceBlendFactor() && Ogre::SBF_ONE == glowing->getDestBlendFactor() && !glowing->getLightingEnabled() );
        ASSERT_TRUE( GUCEF_NULL != glowing && Near( 2.0f, glowing->getDiffuse().r ) );
        Ogre::Pass* wall = GetPass( Group, "Wall" );
        ASSERT_TRUE( GUCEF_NULL != wall && wall->getDepthWriteEnabled() && Near( 0.0f, wall->getDepthBiasConstant() ) );
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind sources: the wind sources of the scene are user data of their nodes: strength, speed, gusts, radius and the point flag" )
    try
    {
        MakeWorkFolder( "mg_wind" );
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Level" );
        const UInt32 source = scene.AddNode( "Wind", (Int32) root );
        CORE::CDataNode* wind = scene.extras.AddChild( "wind", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = wind->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "node", (Int32) source );
        entry->SetAttribute( "strength", 0.3f );
        entry->SetAttribute( "speed", 0.2f );
        entry->SetAttribute( "minGust", 0.5f );
        entry->SetAttribute( "maxGust", 1.5f );
        entry->SetAttribute( "radius", 0.0f );
        entry->SetAttribute( "pointWind", false );
        CORE::CDataNode* missing = wind->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        missing->SetAttribute( "node", 99 );
        CConversionReport report;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "mg_wind", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        ASSERT_TRUE( CookIntermediate( "mg_wind", settings, report ) );
        const CORE::CString text = ReadVfsText( GetProfileDir( "mg_wind" ) + "/pack/Fx/Level/Level.scene" );
        ASSERT_TRUE( Has( text, "name=\"wind\" data=\"0.3 0.2 0.5 1.5 0 0\"" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "a wind source names a node that is not in the scene" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PLUGINGLUE::OGRE::COgreShaderExtensions::Unregister();
}

/*-------------------------------------------------------------------------*/
