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
#include "gucefSFX_CLevelSequenceDefinition.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_COgreShaderExtensions.h"
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#include "pluginglueOGRE_CTransformSubRenderState.h"
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#include "gucefMATERIAL_CMaterialGraph.h"
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#include "assetcookerOGRE_CMaterialScriptWriter.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CVfsPaths.h"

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

/** The number of items of the kind in the report */
UInt32
CountItems( const CConversionReport& report, TReportItemKind kind )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind )
                ++count;
    return count;
}

/** A surface graph of the shading model clearCoat: the outputs clearCoat and clearCoatRoughness are the parameters "coat" and "coatRough" */
CAssetMaterialGraph
MakeCoatGraph( const char* name )
{
    CAssetMaterialGraph graph = MakeSurfaceGraph( name, "clearCoat", "opaque", false );
    const Float32 coat = 0.8f;
    const Float32 coatRough = 0.15f;
    graph.AddParameter( "coat", "float", &coat, 1 );
    graph.AddParameter( "coatRough", "float", &coatRough, 1 );
    graph.outputs[ "clearCoat" ] = graph.AddParameterNode( "coat" );
    graph.outputs[ "clearCoatRoughness" ] = graph.AddParameterNode( "coatRough" );
    return graph;
}

/** A surface graph of the shading model subsurfaceProfile: the output thickness is the parameter "thick" (when 'hasThickness'), the profile is named by 'profile' */
CAssetMaterialGraph
MakeProfileGraph( const char* name, const char* profile, bool hasThickness )
{
    CAssetMaterialGraph graph = MakeSurfaceGraph( name, "subsurfaceProfile", "opaque", false );
    graph.subsurfaceProfile = profile;
    if ( hasThickness )
    {
        const Float32 thick = 0.4f;
        graph.AddParameter( "thick", "float", &thick, 1 );
        graph.outputs[ "thickness" ] = graph.AddParameterNode( "thick" );
    }
    return graph;
}

/** A valid profile of the runtime named 'name': two lobes, a tint on the transmission */
CAssetSubsurfaceProfile
MakeProfile( const char* name )
{
    CAssetSubsurfaceProfile profile;
    profile.name = name;
    profile.source = "unreal";
    profile.meanFreePath[ 0 ] = 0.012f; profile.meanFreePath[ 1 ] = 0.004f; profile.meanFreePath[ 2 ] = 0.002f;
    profile.transmissionTint[ 0 ] = 1.0f; profile.transmissionTint[ 1 ] = 0.5f; profile.transmissionTint[ 2 ] = 0.25f;
    profile.thicknessRemap[ 0 ] = 0.0f; profile.thicknessRemap[ 1 ] = 0.02f;
    profile.ior = 1.4f;
    profile.roughness0 = 0.75f;
    profile.roughness1 = 1.0f;
    profile.lobeMix = 0.85f;
    return profile;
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
CookGraphScene( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty, bool subsurfaceSplit = false )
{
    CConversionReport exportReport;
    exportReport.SelectAsset( AssetPath );
    if ( !CMaterialGraphExporter::Export( scene, "work/" + caseFolder + "/inter", AssetPath, exportReport ) )
        return false;
    CCookSettings settings;
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    if ( subsurfaceSplit )
        settings.settings.SetAttribute( GUCEF::ASSETCOOKER::OGRE::CMaterialScriptWriter::SubsurfaceSplitSetting, true );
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

    GUCEF_TESTFW_TESTCASE( "Material graph: the filter of a graph texture is the 'filtering' of its texture unit (point, linear, trilinear), its anisotropy the 'max_anisotropy' of an anisotropic unit; a texture without a filter keeps the filter of the unit and an unknown filter or anisotropy is a warning" )
    try
    {
        MakeWorkFolder( "mg_filter" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_filter", "albedo" );
        CAssetMaterialGraph graph = MakeSurfaceGraph( "Filtered", "defaultLit", "opaque", false );
        // name, filter, anisotropy
        const char* const units[ 7 ][ 3 ] = { { "t_point", "point", "" }, { "t_linear", "linear", "" }, { "t_bilinear", "bilinear", "" }, { "t_trilinear", "trilinear", "" },
                                              { "t_aniso", "trilinear", "8" }, { "t_none", "", "" }, { "t_odd", "cubic", "3" } };
        Int32 sum = -1;
        for ( UInt32 u=0; u<7; ++u )
        {
            graph.AddTexture( units[ u ][ 0 ], "2d", true );
            CORE::CDataNode* node = graph.textures.GetLastChild();
            if ( 0 != units[ u ][ 1 ][ 0 ] )
                node->SetAttribute( "filter", units[ u ][ 1 ] );
            if ( 0 != units[ u ][ 2 ][ 0 ] )
                node->SetAttribute( "anisotropy", CORE::StringToInt32( units[ u ][ 2 ] ) );
            const Int32 uv = Op( graph, "texCoord", TIds(), "set", 0 );
            const Int32 sampled = Op( graph, "sample2d", Ids( graph.AddTextureNode( units[ u ][ 0 ] ), uv ) );
            const Int32 rgb = Op( graph, "swizzle", Ids( sampled ), "mask", "xyz" );
            sum = sum < 0 ? rgb : Op( graph, "add", Ids( sum, rgb ) );
        }
        graph.outputs[ "emissive" ] = sum;
        const UInt32 material = AddMaterial( scene, "Filtered", &graph, (Int32) albedo );
        CORE::CDataNode* list = scene.materials[ material ].extensions.FindChild( "GUCEF_material_graph" )->FindChild( "textureBindings" );
        for ( UInt32 u=0; u<7; ++u )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", units[ u ][ 0 ] );
            entry->SetAttribute( "texture", (Int32) albedo );
        }

        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_filter", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_filter" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_point", "filtering point point point" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_linear", "filtering linear linear point" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_bilinear", "filtering linear linear point" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_trilinear", "filtering linear linear linear" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_aniso", "filtering anisotropic" ) );
        ASSERT_TRUE( UnitHas( text, "materials_gfx_filtered", "t_aniso", "max_anisotropy 8" ) );
        ASSERT_FALSE( UnitHas( text, "materials_gfx_filtered", "t_trilinear", "max_anisotropy" ) );
        ASSERT_FALSE( UnitHas( text, "materials_gfx_filtered", "t_none", "filtering" ) );
        ASSERT_FALSE( UnitHas( text, "materials_gfx_filtered", "t_odd", "filtering" ) );
        ASSERT_FALSE( UnitHas( text, "materials_gfx_filtered", "t_odd", "max_anisotropy" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "is not point, linear, bilinear or trilinear" ) );

        // an anisotropy that is not 2, 4, 8 or 16 and one with a point filter are warnings: the filter of the texture stays
        MakeWorkFolder( "mg_filter_odd" );
        CAssetScene odd;
        const UInt32 oddAlbedo = AddTexture( odd, "mg_filter_odd", "odd" );
        CAssetMaterialGraph oddGraph = MakeSurfaceGraph( "Odd", "defaultLit", "opaque", false );
        oddGraph.textures.GetFirstChild()->SetAttribute( "filter", "linear" );
        oddGraph.textures.GetFirstChild()->SetAttribute( "anisotropy", (Int32) 3 );
        oddGraph.AddTexture( "pointed", "2d", true );
        oddGraph.textures.GetLastChild()->SetAttribute( "filter", "point" );
        oddGraph.textures.GetLastChild()->SetAttribute( "anisotropy", (Int32) 4 );
        const Int32 oddUv = Op( oddGraph, "texCoord", TIds(), "set", 0 );
        const Int32 oddSampled = Op( oddGraph, "sample2d", Ids( oddGraph.AddTextureNode( "pointed" ), oddUv ) );
        oddGraph.outputs[ "emissive" ] = Op( oddGraph, "swizzle", Ids( oddSampled ), "mask", "xyz" );
        const UInt32 oddMaterial = AddMaterial( odd, "Odd", &oddGraph, (Int32) oddAlbedo );
        CORE::CDataNode* oddList = odd.materials[ oddMaterial ].extensions.FindChild( "GUCEF_material_graph" )->FindChild( "textureBindings" );
        CORE::CDataNode* oddEntry = oddList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        oddEntry->SetAttribute( "name", "pointed" );
        oddEntry->SetAttribute( "texture", (Int32) oddAlbedo );
        CConversionReport oddReport;
        ASSERT_TRUE( CookGraphScene( "mg_filter_odd", odd, oddReport ) );
        ASSERT_TRUE( ReportHas( oddReport, REPORTITEM_WARNING, "is not 2, 4, 8 or 16" ) );
        ASSERT_TRUE( ReportHas( oddReport, REPORTITEM_WARNING, "an anisotropy and a point filter" ) );
        const CORE::CString oddText = ReadVfsText( GetScriptPath( "mg_filter_odd" ) );
        ASSERT_TRUE( UnitHas( oddText, "materials_gfx_odd", "albedo", "filtering linear linear point" ) );
        ASSERT_FALSE( UnitHas( oddText, "materials_gfx_odd", "albedo", "max_anisotropy" ) );
        ASSERT_TRUE( UnitHas( oddText, "materials_gfx_odd", "pointed", "filtering point point point" ) );
        ASSERT_FALSE( UnitHas( oddText, "materials_gfx_odd", "pointed", "max_anisotropy" ) );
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
        const CAssetMaterialGraph coated = MakeCoatGraph( "Coat" );
        const CAssetMaterialGraph skin = MakeSurfaceGraph( "Skin", "preintegratedSkin", "opaque", false );
        AddMaterial( scene, "Sway", &wind, -1 );
        AddMaterial( scene, "Glass", &glass, (Int32) albedo );
        AddMaterial( scene, "Glow", &glow, (Int32) albedo );
        AddMaterial( scene, "Cloth", &cloth, (Int32) albedo );
        AddMaterial( scene, "Coat", &coated, (Int32) albedo );
        AddMaterial( scene, "Skin", &skin, (Int32) albedo );
        CAssetMaterialGraph stain = MakeSurfaceGraph( "Stain", "defaultLit", "translucent", false );
        stain.domain = "decal";
        stain.translucencyLighting = "surfacePerPixel";
        AddMaterial( scene, "Stain", &stain, (Int32) albedo );
        CAssetMaterialGraph sliced = MakeSurfaceGraph( "Sliced", "defaultLit", "opaque", false );
        sliced.textures.GetFirstChild()->SetAttribute( "kind", "2dArray" );
        AddMaterial( scene, "Sliced", &sliced, (Int32) albedo );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_blend", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_blend" ) );

        ASSERT_TRUE( Has( text, "material \"materials_gfx_sway/caster\"" ) && BlockHas( text, "materials_gfx_sway", "shadow_caster_material \"materials_gfx_sway/caster\"" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_sway/caster", "gucef_transform graph \"" ) && BlockHas( text, "materials_gfx_sway/caster", "ambient 1 1 1" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_glass", "scene_blend alpha_blend" ) && BlockHas( text, "materials_gfx_glass", "depth_write off" ) && BlockHas( text, "materials_gfx_glass", "cull_hardware none" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_glow", "scene_blend src_alpha one" ) && BlockHas( text, "materials_gfx_glow", "gucef_lighting unlit" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_cloth", "gucef_lighting cloth" ) && !BlockHas( text, "materials_gfx_cloth", "depth_write off" ) );
        // the clear coat is a model of the runtime: the graph is applied, the script has no option for it
        ASSERT_TRUE( BlockHas( text, "materials_gfx_coat", "gucef_material_graph" ) && BlockHas( text, "materials_gfx_coat", "gucef_lighting clearCoat\n" ) );
        ASSERT_FALSE( BlockHas( text, "materials_gfx_coat", "lighting_stage metal_roughness" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_APPROXIMATION ) );
        // a graph of the decal domain has the depth states of a decal, a surface with a blend has not
        ASSERT_TRUE( BlockHas( text, "materials_gfx_stain", "gucef_material_graph" ) && BlockHas( text, "materials_gfx_stain", "scene_blend alpha_blend" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_stain", "depth_write off" ) && BlockHas( text, "materials_gfx_stain", "depth_func less_equal" ) && BlockHas( text, "materials_gfx_stain", "depth_bias 1 1" ) );
        ASSERT_FALSE( BlockHas( text, "materials_gfx_glass", "depth_bias" ) );
        // a texture that the graph declares as an array is loaded as one
        ASSERT_TRUE( BlockHas( text, "materials_gfx_sliced", " 2darray" ) && !BlockHas( text, "materials_gfx_glass", " 2darray" ) );
        // the model the runtime does not have leaves the plain material and is reported
        ASSERT_FALSE( BlockHas( text, "materials_gfx_skin", "gucef_material_graph" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_skin", "lighting_stage metal_roughness" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "preintegratedSkin" ) );

        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_blend" ) ) );
        Ogre::Pass* glassPass = GetPass( Group, "Glass" );
        ASSERT_TRUE( GUCEF_NULL != glassPass && Ogre::SBF_SOURCE_ALPHA == glassPass->getSourceBlendFactor() && Ogre::SBF_ONE_MINUS_SOURCE_ALPHA == glassPass->getDestBlendFactor() );
        ASSERT_TRUE( GUCEF_NULL != glassPass && !glassPass->getDepthWriteEnabled() && Ogre::CULL_NONE == glassPass->getCullingMode() );
        Ogre::Pass* glowPass = GetPass( Group, "Glow" );
        ASSERT_TRUE( GUCEF_NULL != glowPass && Ogre::SBF_SOURCE_ALPHA == glowPass->getSourceBlendFactor() && Ogre::SBF_ONE == glowPass->getDestBlendFactor() );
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

    GUCEF_TESTFW_TESTCASE( "Material graph: a clear coat graph keeps its outputs clearCoat and clearCoatRoughness in the cooked graph and the script has the model clearCoat; the runtime parses the script and loads the cooked graph with both outputs" )
    try
    {
        MakeWorkFolder( "mg_coat" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_coat", "albedo" );
        const CAssetMaterialGraph coated = MakeCoatGraph( "Coat" );
        const UInt32 material = AddMaterial( scene, "Coat", &coated, (Int32) albedo );
        const Float32 coat = 0.6f;
        SetInstanceValue( scene, material, "coat", &coat, 1 );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_coat", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_coat" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_coat", "\n                gucef_lighting clearCoat\n" ) );
        ASSERT_FALSE( BlockHas( text, "materials_gfx_coat", " profile " ) );
        // the value of the instance is a script value, the other parameter keeps the default of the graph
        ASSERT_TRUE( BlockHas( text, "materials_gfx_coat", "gucef_material_param \"coat\" 0.6" ) && !BlockHas( text, "materials_gfx_coat", "gucef_material_param \"coatRough\"" ) );

        const CORE::CString resource = GetGraphResource( text, "materials_gfx_coat", "gucef_transform" );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_coat" ) + "/" + resource, graph ) );
        ASSERT_TRUE( "clearCoat" == graph.shadingModel && graph.subsurfaceProfile.IsNULLOrEmpty() );
        ASSERT_TRUE( graph.outputs.find( "clearCoat" ) != graph.outputs.end() && graph.outputs.find( "clearCoatRoughness" ) != graph.outputs.end() );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );
        ASSERT_TRUE( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) && TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS ) );

        // Ogre reads the script and the lighting state has the model
        ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() || PLUGINGLUE::OGRE::COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator::getSingleton() ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_coat" ) ) );
        typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState TLighting;
        const TLighting* lighting = static_cast< const TLighting* >( GetState( Group, "Coat", TLighting::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != lighting && TLighting::SHADING_MODEL_CLEAR_COAT == lighting->GetShadingModel() && lighting->GetProfile().empty() );
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a hair graph is cooked with the model hair, the script has the lighting state hair and the ribbon state, the runtime parses both and the cooked graph compiles with the hair outputs" )
    try
    {
        MakeWorkFolder( "mg_hair" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_hair", "albedo" );
        CAssetMaterialGraph hairGraph = MakeSurfaceGraph( "Hair", "hair", "opaque", false );
        const Float32 backlit = 0.7f;
        hairGraph.AddParameter( "backlit", "float", &backlit, 1 );
        hairGraph.outputs[ "customData0" ] = hairGraph.AddParameterNode( "backlit" );
        const UInt32 material = AddMaterial( scene, "Hair", &hairGraph, (Int32) albedo );
        CAssetMaterialGraph lit = MakeSurfaceGraph( "Lit", "defaultLit", "opaque", false );
        AddMaterial( scene, "Lit", &lit, (Int32) albedo );
        (void) material;
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_hair", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_hair" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_hair", "\n                gucef_lighting hair\n" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_hair", "\n                gucef_hair_ribbon on\n" ) );
        // the ribbon state belongs to the shading model hair only
        ASSERT_FALSE( BlockHas( text, "materials_gfx_lit", "gucef_hair_ribbon" ) );

        const CORE::CString resource = GetGraphResource( text, "materials_gfx_hair", "gucef_transform" );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_hair" ) + "/" + resource, graph ) );
        ASSERT_TRUE( "hair" == graph.shadingModel );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );
        // the pixel stage compiles the graph with the model hair and has the outputs that the hair lighting reads
        UInt32 needs = 0;
        CORE::CString::StringSet textures;
        ASSERT_TRUE( TCompiler::GetPixelStageNeeds( graph, needs, textures, problem ) );
        ASSERT_TRUE( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_BASE_COLOR ) && TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_ROUGHNESS ) &&
                     TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_METALLIC ) && TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) );

        // Ogre reads the script: the lighting state has the model hair with the defaults of its options, the pass has the ribbon state
        ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() || PLUGINGLUE::OGRE::COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator::getSingleton() ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_hair" ) ) );
        typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState TLighting;
        const TLighting* lighting = static_cast< const TLighting* >( GetState( Group, "Hair", TLighting::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != lighting && TLighting::SHADING_MODEL_HAIR == lighting->GetShadingModel() );
        ASSERT_TRUE( PLUGINGLUE::OGRE::CHairLightingSubRenderState::HAIR_MODEL_MARSCHNER == lighting->GetHairModel() && fabsf( lighting->GetHairShift() - 0.035f ) < 1.0e-6f );
        ASSERT_TRUE( GUCEF_NULL != GetState( Group, "Hair", PLUGINGLUE::OGRE::CHairRibbonSubRenderState::GetTypeName() ) );
        const TLighting* litState = static_cast< const TLighting* >( GetState( Group, "Lit", TLighting::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != litState && TLighting::SHADING_MODEL_DEFAULT_LIT == litState->GetShadingModel() );
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a subsurface profile graph (the thickness output, the profile of the asset) is cooked with its .gupsss file in the codec of the cook, the cooked graph and the option profile of the script name that file, the file is listed with the files of the graph and the runtime loads it and reads the script" )
    try
    {
        MakeWorkFolder( "mg_sss" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_sss", "albedo" );
        CAssetSubsurfaceProfile profile = MakeProfile( "Skin" );
        profile.transmissionMode = "thin";
        scene.subsurfaceProfiles.push_back( profile );
        // by the name of its resource: the same profile
        const CAssetMaterialGraph face = MakeProfileGraph( "Face", "Skin.gupsss.json", true );
        const CAssetMaterialGraph hand = MakeProfileGraph( "Hand", "Skin", true );
        AddMaterial( scene, "Face", &face, (Int32) albedo );
        AddMaterial( scene, "Hand", &hand, (Int32) albedo );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_sss", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_sss" ) );

        // the option profile of the lighting state names the cooked file; both materials share the one file
        const CORE::CString marker = "gucef_lighting subsurfaceProfile profile \"";
        const Int32 at = text.HasSubstr( marker );
        ASSERT_TRUE( at >= 0 );
        const CORE::CString resource = at < 0 ? CORE::CString::Empty : text.SubstrFromRange( (UInt32) at + marker.Length(), text.Length() ).ParseElements( '"', false )[ 0 ];
        ASSERT_TRUE( Has( resource, "Skin.gupsss.json" ) );
        ASSERT_TRUE( BlockHas( text, "materials_gfx_hand", marker + resource + "\"" ) && BlockHas( text, "materials_gfx_face", marker + resource + "\"" ) );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "mg_sss" ) + "/" + resource ) );

        // the cooked file is the profile with every value
        CORE::CDataNode document;
        MATERIAL::CSubsurfaceProfile cooked;
        ASSERT_TRUE( CDataFileCodec::Load( GetProfileDir( "mg_sss" ) + "/" + resource, document ) );
        const CORE::CDataNode* root = &document;
        if ( root->GetName().IsNULLOrEmpty() && 1 == root->GetNrOfChildNodes() && root->GetFirstChild()->HasChildren() )
            root = root->GetFirstChild();
        ASSERT_TRUE( cooked.Deserialize( *root ) && cooked.HasSameValues( profile ) && "thin" == cooked.transmissionMode );

        // the cooked graph names the cooked file and has the thickness
        const CORE::CString graphResource = GetGraphResource( text, "materials_gfx_face", "gucef_transform" );
        MATERIAL::CMaterialGraph graph;
        ASSERT_TRUE( LoadCookedGraph( GetProfileDir( "mg_sss" ) + "/" + graphResource, graph ) );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) && "subsurfaceProfile" == graph.shadingModel && resource == graph.subsurfaceProfile );
        ASSERT_TRUE( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_THICKNESS ) );

        // the runtime reads the script (the option) and loads the profile the way the lighting state does
        ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() || PLUGINGLUE::OGRE::COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator::getSingleton() ) );
        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_sss" ) ) );
        typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState TLighting;
        const TLighting* lighting = static_cast< const TLighting* >( GetState( Group, "Face", TLighting::GetTypeName() ) );
        ASSERT_TRUE( GUCEF_NULL != lighting && TLighting::SHADING_MODEL_SUBSURFACE_PROFILE == lighting->GetShadingModel() && resource == lighting->GetProfile().c_str() );
        PLUGINGLUE::OGRE::CSubsurfaceProfileLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary();
        library.Clear();
        MATERIAL::CSubsurfaceProfile loaded;
        ASSERT_TRUE( library.Load( resource, problem, Group ) && library.GetProfile( resource, loaded ) && loaded.HasSameValues( profile ) );
        library.Clear();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the option split of the lighting state is written for the profile graphs of the blends opaque and masked only when the cook setting subsurfaceSplit confirms that the runtime has the subsurface compositor; the runtime reads it as the split output" )
    try
    {
        typedef PLUGINGLUE::OGRE::CPbrLightingSubRenderState TLighting;
        ASSERT_TRUE( PLUGINGLUE::OGRE::COgreShaderExtensions::IsRegistered() || PLUGINGLUE::OGRE::COgreShaderExtensions::Register( Ogre::RTShader::ShaderGenerator::getSingleton() ) );
        for ( UInt32 confirmed=0; confirmed<2; ++confirmed )
        {
            const CORE::CString folder = confirmed ? "mg_split_on" : "mg_split_off";
            MakeWorkFolder( folder );
            CAssetScene scene;
            const UInt32 albedo = AddTexture( scene, folder, "albedo" );
            scene.subsurfaceProfiles.push_back( MakeProfile( "Skin" ) );
            const CAssetMaterialGraph opaque = MakeProfileGraph( "Opaque", "Skin", true );
            CAssetMaterialGraph masked = MakeProfileGraph( "Masked", "Skin", true );
            masked.blend = "masked";
            CAssetMaterialGraph glass = MakeProfileGraph( "Glass", "Skin", true );
            glass.blend = "translucent";
            glass.translucencyLighting = "surfacePerPixel";
            const CAssetMaterialGraph plain = MakeCoatGraph( "Plain" );
            AddMaterial( scene, "Opaque", &opaque, (Int32) albedo );
            AddMaterial( scene, "Masked", &masked, (Int32) albedo );
            AddMaterial( scene, "Glass", &glass, (Int32) albedo );
            AddMaterial( scene, "Plain", &plain, (Int32) albedo );
            CConversionReport report;
            ASSERT_TRUE( CookGraphScene( folder, scene, report, CORE::CString::Empty, 0 != confirmed ) );
            ASSERT_FALSE( report.HasFailures() );
            const CORE::CString text = ReadVfsText( GetScriptPath( folder ) );
            ASSERT_TRUE( BlockHas( text, "materials_gfx_opaque", "gucef_lighting subsurfaceProfile profile \"" ) );
            ASSERT_TRUE( BlockHas( text, "materials_gfx_opaque", "\" split on" ) == ( 0 != confirmed ) );
            ASSERT_TRUE( BlockHas( text, "materials_gfx_masked", "\" split on" ) == ( 0 != confirmed ) );
            // a blended pass cannot be split by the compositor: never written
            ASSERT_FALSE( BlockHas( text, "materials_gfx_glass", " split on" ) );
            ASSERT_FALSE( BlockHas( text, "materials_gfx_plain", " split on" ) );

            ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( folder ) ) );
            const TLighting* opaqueLighting = static_cast< const TLighting* >( GetState( Group, "Opaque", TLighting::GetTypeName() ) );
            const TLighting* maskedLighting = static_cast< const TLighting* >( GetState( Group, "Masked", TLighting::GetTypeName() ) );
            const TLighting* glassLighting = static_cast< const TLighting* >( GetState( Group, "Glass", TLighting::GetTypeName() ) );
            ASSERT_TRUE( GUCEF_NULL != opaqueLighting );
            ASSERT_TRUE( GUCEF_NULL != maskedLighting );
            ASSERT_TRUE( GUCEF_NULL != glassLighting );
            if ( GUCEF_NULL != opaqueLighting )
            {
                ASSERT_TRUE( opaqueLighting->IsSplitOutput() == ( 0 != confirmed ) );
            }
            if ( GUCEF_NULL != maskedLighting )
            {
                ASSERT_TRUE( maskedLighting->IsSplitOutput() == ( 0 != confirmed ) );
            }
            if ( GUCEF_NULL != glassLighting )
            {
                ASSERT_FALSE( glassLighting->IsSplitOutput() );
            }
            DropOgreGroup( Group );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a profile file of the intermediate (next to the graph file, in the codec of its extension) is cooked in the codec of the cook setting: a binary data node codec gives .gupsss.dnc that the runtime loads; a profile with the transmission mode regular and no thickness output is reported as information" )
    try
    {
        MakeWorkFolder( "mg_sssfile" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_sssfile", "albedo" );
        const CAssetMaterialGraph wax = MakeProfileGraph( "Wax", "Candle.gupsss.json", false );
        AddMaterial( scene, "Wax", &wax, (Int32) albedo );
        const CAssetSubsurfaceProfile profile = MakeProfile( "Candle" );
        CORE::CDataNode document;
        ASSERT_TRUE( profile.Serialize( document ) );
        const CORE::CString folder = CVfsPaths::WithoutExtension( CVfsPaths::Join( "work/mg_sssfile/inter", AssetPath ) ) + ".materialgraphs";
        ASSERT_TRUE( CCanonicalJson::Store( CVfsPaths::Join( folder, "Candle.gupsss.json" ), document ) );

        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_sssfile", scene, report, "dnc" ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "Candle.gupsss.json has the transmission mode regular and the graph has no output thickness" ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_sssfile" ) );
        const CORE::CString marker = "gucef_lighting subsurfaceProfile profile \"";
        const Int32 at = text.HasSubstr( marker );
        ASSERT_TRUE( at >= 0 );
        const CORE::CString resource = at < 0 ? CORE::CString::Empty : text.SubstrFromRange( (UInt32) at + marker.Length(), text.Length() ).ParseElements( '"', false )[ 0 ];
        ASSERT_TRUE( Has( resource, "Candle.gupsss.dnc" ) && VfsFileExists( GetProfileDir( "mg_sssfile" ) + "/" + resource ) );

        ASSERT_TRUE( UseOgreGroup( Group, GetProfileDir( "mg_sssfile" ) ) );
        PLUGINGLUE::OGRE::CSubsurfaceProfileLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary();
        library.Clear();
        CORE::CString problem;
        MATERIAL::CSubsurfaceProfile loaded;
        ASSERT_TRUE( library.Load( resource, problem, Group ) && library.GetProfile( resource, loaded ) && loaded.HasSameValues( profile ) );
        library.Clear();
        DropOgreGroup( Group );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a profile that is missing, is no profile, is not valid or has a control the runtime does not have (scatteringDistribution, boundaryColorBleed) is refused by name: the graph is not applied, the material keeps its plain pass, no profile file is written" )
    try
    {
        MakeWorkFolder( "mg_ssserr" );
        CAssetScene scene;
        const UInt32 albedo = AddTexture( scene, "mg_ssserr", "albedo" );
        CAssetSubsurfaceProfile distribution = MakeProfile( "Distrib" );
        distribution.scatteringDistribution = 0.5f;
        CAssetSubsurfaceProfile bleed = MakeProfile( "Bleed" );
        bleed.boundaryColorBleed[ 1 ] = 0.5f;
        CAssetSubsurfaceProfile invalid = MakeProfile( "Invalid" );
        invalid.ior = 1.0f;
        scene.subsurfaceProfiles.push_back( distribution );
        scene.subsurfaceProfiles.push_back( bleed );
        scene.subsurfaceProfiles.push_back( invalid );
        const CAssetMaterialGraph missing = MakeProfileGraph( "Missing", "Nope.gupsss.json", true );
        const CAssetMaterialGraph spread = MakeProfileGraph( "Spread", "Distrib.gupsss.json", true );
        const CAssetMaterialGraph colour = MakeProfileGraph( "Colour", "Bleed.gupsss.json", true );
        const CAssetMaterialGraph broken = MakeProfileGraph( "Broken", "Invalid.gupsss.json", true );
        const CAssetMaterialGraph other = MakeProfileGraph( "Other", "NotAProfile.gupsss.json", true );
        AddMaterial( scene, "Missing", &missing, (Int32) albedo );
        AddMaterial( scene, "Spread", &spread, (Int32) albedo );
        AddMaterial( scene, "Colour", &colour, (Int32) albedo );
        AddMaterial( scene, "Broken", &broken, (Int32) albedo );
        AddMaterial( scene, "Other", &other, (Int32) albedo );
        // a file that is no profile
        CORE::CDataNode notProfile;
        notProfile.SetAttribute( "format", "gupother" );
        notProfile.SetAttribute( "ior", 3.0f );
        const CORE::CString folder = CVfsPaths::WithoutExtension( CVfsPaths::Join( "work/mg_ssserr/inter", AssetPath ) ) + ".materialgraphs";
        ASSERT_TRUE( CCanonicalJson::Store( CVfsPaths::Join( folder, "NotAProfile.gupsss.json" ), notProfile ) );

        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_ssserr", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the subsurface profile Nope.gupsss.json of the shading model subsurfaceProfile cannot be used" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the subsurface profile Distrib.gupsss.json has the control scatteringDistribution that the runtime does not have" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the subsurface profile Bleed.gupsss.json has the control boundaryColorBleed that the runtime does not have" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "boundaryColorBleed (missing: the function by which the colour tints the taps of the screen space kernel" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "scatteringDistribution (missing: the function by which the value changes the scattering of the Burley profile" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "the subsurface profile Invalid.gupsss.json is not valid" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "NotAProfile.gupsss.json is no subsurface profile" ) );
        const CORE::CString text = ReadVfsText( GetScriptPath( "mg_ssserr" ) );
        static const char* const names[ 5 ] = { "missing", "spread", "colour", "broken", "other" };
        for ( UInt32 n=0; n<5; ++n )
        {
            const CORE::CString material = CORE::CString( PassPrefix ) + names[ n ];
            ASSERT_TRUE( Has( text, "material \"" + material + "\"" ) );
            ASSERT_FALSE( BlockHas( text, material, "gucef_material_graph" ) || BlockHas( text, material, "gucef_lighting" ) );
            ASSERT_TRUE( BlockHas( text, material, "lighting_stage metal_roughness" ) );
        }
        ASSERT_FALSE( Has( text, ".gupsss." ) );

        // the runtime refuses the file that is no profile too
        ASSERT_TRUE( UseOgreGroup( Group, folder, false ) );
        PLUGINGLUE::OGRE::CSubsurfaceProfileLibrary& library = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetSubsurfaceProfileLibrary();
        library.Clear();
        CORE::CString problem;
        ASSERT_FALSE( library.Load( "NotAProfile.gupsss.json", problem, Group ) );
        ASSERT_TRUE( Has( problem, "is no subsurface profile" ) );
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

    GUCEF_TESTFW_TESTCASE( "Material graph: the tracks of a sequence name the cooked materials with the graph and the cooked collections; one without a graph or a reader is left out with a warning" )
    try
    {
        MakeWorkFolder( "mg_sequence" );
        CAssetScene scene;
        const CAssetMaterialGraph surface = MakeSurfaceGraph( "Skin", "defaultLit", "opaque", false );
        const UInt32 skin = AddMaterial( scene, "Skin", &surface, (Int32) AddTexture( scene, "mg_sequence", "albedo" ) );
        const UInt32 plain = AddMaterial( scene, "Plain", GUCEF_NULL, -1 );
        // the triangles below an outfit that is not worn have a material of their own
        CAssetHiddenFaceSet coat;
        coat.name = "Coat";
        coat.active = false;
        scene.hiddenFaceSets.push_back( coat );
        CAssetSubMesh covered = scene.meshes[ 0 ].subMeshes[ 0 ];
        covered.hiddenBy = 1;
        scene.meshes[ 0 ].subMeshes.push_back( covered );
        scene.parameterCollections.resize( 1 );
        scene.parameterCollections[ 0 ].name = "Weather";
        scene.parameterCollections[ 0 ].SetScalar( "wetness", 0.75f );

        CAssetSequence sequence;
        sequence.name = "Intro";
        sequence.end = 2.0f;
        CAssetSequence::SMaterialTrack track;
        track.parameter = "rough";
        track.component = 0;
        track.keys.resize( 2 );
        track.keys[ 1 ].time = 2.0f;
        track.keys[ 1 ].value = 1.0f;
        track.material = (Int32) skin;
        sequence.materials.push_back( track );
        track.material = (Int32) plain;
        sequence.materials.push_back( track );
        // factors: those of a plain material, of one that is unlit and of one whose textures hold them
        const UInt32 unlit = AddMaterial( scene, "Bright", GUCEF_NULL, -1 );
        scene.materials[ unlit ].unlit = true;
        const UInt32 packed = AddMaterial( scene, "Packed", GUCEF_NULL, -1 );
        scene.materials[ packed ].metallicRoughnessTexture.textureIndex = (Int32) AddTexture( scene, "mg_sequence", "packed" );
        scene.materials[ packed ].emissiveTexture.textureIndex = scene.materials[ packed ].metallicRoughnessTexture.textureIndex;
        scene.materials[ plain ].emissiveStrength = 3.0f;
        const char* const factors[ 4 ] = { "baseColorFactor", "emissiveFactor", "metallicFactor", "roughnessFactor" };
        const UInt32 owners[ 3 ] = { plain, unlit, packed };
        for ( UInt32 m=0; m<3; ++m )
            for ( UInt32 f=0; f<4; ++f )
            {
                track.material = (Int32) owners[ m ];
                track.parameter = factors[ f ];
                sequence.materials.push_back( track );
            }
        track.material = -1;
        track.parameter = "wetness";
        const char* const collections[ 3 ] = { "Weather", "gucef:wind", "Unread" };
        for ( UInt32 c=0; c<3; ++c )
        {
            track.collection = collections[ c ];
            sequence.materials.push_back( track );
        }
        scene.sequences.push_back( sequence );
        CConversionReport report;
        ASSERT_TRUE( CookGraphScene( "mg_sequence", scene, report ) );

        SFX::CLevelSequenceDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( SFX::CLevelSequenceDefinition::Load( GetProfileDir( "mg_sequence" ) + "/pack/Materials/Gfx/Gfx.Intro.gupseq.json", definition, problem ) );
        ASSERT_TRUE( 4 + 6 == definition.m_materials.size() );
        if ( 4 + 6 == definition.m_materials.size() )
        {
            for ( UInt32 t=2; t<8; ++t )
            {
                const SFX::CLevelSequenceDefinition::SMaterialTrack& moved = definition.m_materials[ t ];
                ASSERT_TRUE( factors[ t < 6 ? t - 2 : 0 ] == moved.parameter && moved.collection.IsNULLOrEmpty() && 2 == moved.keys.size() );
                ASSERT_TRUE( Near( 3 == t ? 3.0f : 1.0f, moved.keys[ 1 ].value ) );
            }
            definition.m_materials.erase( definition.m_materials.begin() + 2, definition.m_materials.begin() + 8 );
            const CORE::CString script = ReadVfsText( GetScriptPath( "mg_sequence" ) );
            for ( UInt32 t=0; t<2; ++t )
            {
                ASSERT_TRUE( "rough" == definition.m_materials[ t ].parameter && definition.m_materials[ t ].collection.IsNULLOrEmpty() && 2 == definition.m_materials[ t ].keys.size() );
                ASSERT_TRUE( BlockHas( script, definition.m_materials[ t ].material, "gucef_material_graph" ) );
            }
            ASSERT_TRUE( definition.m_materials[ 0 ].material != definition.m_materials[ 1 ].material );
            ASSERT_TRUE( definition.m_materials[ 2 ].material.IsNULLOrEmpty() && definition.m_materials[ 2 ].collection.EndsWith( ".gupmpc.json" ) && VfsFileExists( GetProfileDir( "mg_sequence" ) + "/" + definition.m_materials[ 2 ].collection ) );
            ASSERT_TRUE( "gucef:wind" == definition.m_materials[ 3 ].collection );
        }
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "names a material without a cooked material graph" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "names the parameter collection Unread" ) );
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
