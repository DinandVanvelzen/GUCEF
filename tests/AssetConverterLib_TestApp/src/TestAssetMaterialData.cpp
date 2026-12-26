/*
 *  AssetConverterLib_TestApp: Tests of the data of materials and lights: template graphs, IES profiles, curves, the DDS writer, the sidecar, the scene and the graph exporter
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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#include "gucefMATERIAL_CMaterialGraphEvaluator.h"
#define GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#include "AssetConverterLib_CMaterialGraphTemplateBuilder.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHTEMPLATEBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#include "AssetConverterLib_CMaterialGraphExporter.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CIESPROFILEREADER_H
#include "AssetConverterLib_CIesProfileReader.h"
#define ASSETCONVERTERLIB_CIESPROFILEREADER_H
#endif /* ASSETCONVERTERLIB_CIESPROFILEREADER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#include "AssetConverterLib_CAssetLightProfile.h"
#define ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCURVE_H
#include "AssetConverterLib_CAssetCurve.h"
#define ASSETCONVERTERLIB_CASSETCURVE_H
#endif /* ASSETCONVERTERLIB_CASSETCURVE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H
#include "AssetConverterLib_CAssetParameterCollection.h"
#define ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H
#endif /* ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H
#include "AssetConverterLib_CAssetSubsurfaceProfile.h"
#define ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#include "AssetConverterLib_CAssetPhysicalMaterial.h"
#define ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CDDSIMAGEWRITER_H
#include "AssetConverterLib_CDdsImageWriter.h"
#define ASSETCONVERTERLIB_CDDSIMAGEWRITER_H
#endif /* ASSETCONVERTERLIB_CDDSIMAGEWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H
#include "AssetConverterLib_CConversionReportEntry.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#include "AssetConverterLib_CAssetSceneSummary.h"
#define ASSETCONVERTERLIB_CASSETSCENESUMMARY_H
#endif /* ASSETCONVERTERLIB_CASSETSCENESUMMARY_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetMaterialData.h"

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

/** Gives the same colour for every texture */
class CConstantSampler : public MATERIAL::CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) uvw;
        (void) dims;
        // a normal texture of a flat surface, and a grey for the others
        rgba[ 0 ] = rgba[ 1 ] = 0.5f; rgba[ 2 ] = texture.HasSubstr( "Normal", true ) >= 0 ? 1.0f : 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

CORE::CDataNode*
AddExtension( CAssetMaterial& material, const char* name )
{
    return material.m_extensions.AddChild( name, GUCEF_DATATYPE_OBJECT );
}

void
AddTextureInfo( CORE::CDataNode* extension, const char* name, Int32 index )
{
    CORE::CDataNode* info = extension->AddChild( name, GUCEF_DATATYPE_OBJECT );
    info->SetAttribute( "index", index );
    info->SetAttribute( "texCoord", (Int32) 0 );
}

/** The value of an output of a graph for a constant texture colour; false when it cannot be evaluated */
bool
EvaluateOutput( const CAssetMaterialGraph& graph, const char* output, Float32 out[ 4 ], UInt32& width )
{
    CConstantSampler sampler;
    MATERIAL::CMaterialGraphEvaluator evaluator( graph, sampler );
    return evaluator.Evaluate( output, MATERIAL::CMaterialGraphEvaluator::SContext(), out, width );
}

bool
HasBinding( const CMaterialGraphTemplateBuilder::TTextureBindingVector& bindings, const char* name, Int32 textureIndex )
{
    for ( size_t i=0; i<bindings.size(); ++i )
        if ( bindings[ i ].name == name && bindings[ i ].textureIndex == textureIndex )
            return true;
    return false;
}

CAssetMaterial
MakeCoatedMaterial( void )
{
    CAssetMaterial material;
    material.m_name = "Coated";
    material.m_baseColorFactor[ 0 ] = 1.0f; material.m_baseColorFactor[ 1 ] = 0.5f; material.m_baseColorFactor[ 2 ] = 0.25f; material.m_baseColorFactor[ 3 ] = 1.0f;
    material.m_baseColorTexture = CAssetTextureReference( 3 );
    material.m_metallicFactor = 0.2f;
    material.m_roughnessFactor = 0.6f;
    CORE::CDataNode* coat = AddExtension( material, "KHR_materials_clearcoat" );
    coat->SetAttribute( "clearcoatFactor", 0.7f );
    coat->SetAttribute( "clearcoatRoughnessFactor", 0.3f );
    AddTextureInfo( coat, "clearcoatNormalTexture", 4 );
    return material;
}

CAssetMaterialGraph
MakeGraph( const char* name, Float32 roughness )
{
    CAssetMaterialGraph graph;
    graph.name = name;
    graph.outputs[ "roughness" ] = graph.AddConstant( &roughness, 1 );
    return graph;
}

CAssetLightProfile
MakeLightProfile( const char* name )
{
    CAssetLightProfile profile;
    profile.name = name;
    profile.source = "ies";
    profile.verticalAngles.push_back( 0.0f ); profile.verticalAngles.push_back( 90.0f );
    profile.candela.push_back( 1.0f ); profile.candela.push_back( 0.0f );
    profile.maxCandela = 500.0f;
    profile.lumens = 800.0f;
    return profile;
}

/** Whether the profile of the symmetric test file reads as 1, 0.8, 0.5, 0.2 and 0 at 0 to 180 degrees */
bool
IsSymmetricProfile( const CAssetLightProfile& profile )
{
    return Near( 1.0f, profile.Evaluate( 0.0f, 0.0f ) ) && Near( 0.9f, profile.Evaluate( 22.5f, 123.0f ) ) && Near( 0.5f, profile.Evaluate( 90.0f, 0.0f ) ) &&
           Near( 0.2f, profile.Evaluate( 135.0f, 270.0f ) ) && Near( 0.0f, profile.Evaluate( 180.0f, 0.0f ) );
}

const char* const SymmetricIes =
    "IESNA:LM-63-2002\n[TEST] synthetic\n[MANUFAC] nobody\nTILT=NONE\n"
    "1 1000 1 5 1 1 2 0.1 0.1 0\n1 1 10\n0 45 90 135 180\n0\n1000 800 500 200 0\n";

const char* const FullIes =
    "IESNA:LM-63-2002\n[TEST] synthetic\nTILT=NONE\n"
    "1 1000 1 2 5 1 2 0.1 0.1 0\n1 1 10\n0 90\n0 90 180 270 360\n"
    "1000 0\n500 0\n1000 0\n500 0\n1000 0\n";

CAssetCurve
MakeRamp( void )
{
    CAssetCurve curve;
    curve.name = "Ramp";
    CAssetCurve::SChannel channel;
    CAssetCurve::SKey first( 0.0f, 0.0f ), last( 1.0f, 10.0f );
    first.leaveTangent = first.arriveTangent = 10.0f;
    last.leaveTangent = last.arriveTangent = 10.0f;
    channel.keys.push_back( first );
    channel.keys.push_back( last );
    curve.channels.push_back( channel );
    return curve;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetMaterialDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material data: a material needs a graph for its extensions, and a material with a graph is not made one" )
    try
    {
        CAssetMaterial plain;
        ASSERT_FALSE( CMaterialGraphTemplateBuilder::NeedsGraph( plain ) );
        plain.m_normalTexture = CAssetTextureReference( 1 );
        ASSERT_FALSE( CMaterialGraphTemplateBuilder::NeedsGraph( plain ) );
        plain.m_normalTexture.scale = 2.0f;
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::NeedsGraph( plain ) );
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::NeedsGraph( MakeCoatedMaterial() ) );

        CAssetMaterial withGraph;
        AddExtension( withGraph, "GUCEF_material_graph" );
        CAssetMaterialGraph graph;
        CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
        CORE::CString::StringVector problems;
        ASSERT_FALSE( CMaterialGraphTemplateBuilder::Build( withGraph, graph, bindings, problems ) );
        ASSERT_FALSE( problems.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the template graph of a coated material evaluates to the values of the material" )
    try
    {
        CAssetMaterial material = MakeCoatedMaterial();
        CAssetMaterialGraph graph;
        CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
        CORE::CString::StringVector problems;
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( material, graph, bindings, problems ) );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );
        ASSERT_TRUE( "clearCoat" == graph.shadingModel );
        ASSERT_TRUE( HasBinding( bindings, "BaseColorTexture", 3 ) && HasBinding( bindings, "ClearcoatNormalTexture", 4 ) );

        // the texture is 0.5 everywhere: the base colour is the factor times it
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( EvaluateOutput( graph, "baseColor", out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.5f, out[ 0 ] ) && Near( 0.25f, out[ 1 ] ) && Near( 0.125f, out[ 2 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "metallic", out, width ) && Near( 0.2f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "roughness", out, width ) && Near( 0.6f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "clearCoat", out, width ) && Near( 0.7f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "clearCoatRoughness", out, width ) && Near( 0.3f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "clearCoatNormal", out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.0f, out[ 0 ] ) && Near( 0.0f, out[ 1 ] ) && Near( 1.0f, out[ 2 ] ) );

        // the same graph and bindings every time
        CAssetMaterialGraph again;
        CMaterialGraphTemplateBuilder::TTextureBindingVector againBindings;
        CORE::CString::StringVector againProblems;
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( material, again, againBindings, againProblems ) );
        ASSERT_TRUE( graph.GetHash() == again.GetHash() && bindings.size() == againBindings.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the template graph carries transmission, the index of refraction, sheen, anisotropy, volume and the GUCEF shading and blend extensions" )
    try
    {
        CAssetMaterial material;
        material.m_name = "Glass";
        CORE::CDataNode* transmission = AddExtension( material, "KHR_materials_transmission" );
        transmission->SetAttribute( "transmissionFactor", 0.25f );
        AddExtension( material, "KHR_materials_ior" )->SetAttribute( "ior", 1.5f );
        CORE::CDataNode* volume = AddExtension( material, "KHR_materials_volume" );
        volume->SetAttribute( "thicknessFactor", 0.2f );
        volume->SetAttribute( "attenuationDistance", 0.2f );
        CORE::CDataNode::TVariantVector tint;
        tint.push_back( CORE::CVariant( 0.5f ) ); tint.push_back( CORE::CVariant( 1.0f ) ); tint.push_back( CORE::CVariant( 1.0f ) );
        volume->SetValuesOfChildByName( "attenuationColor", tint );
        AddExtension( material, "KHR_materials_anisotropy" )->SetAttribute( "anisotropyStrength", 0.4f );
        CORE::CDataNode* shading = AddExtension( material, "GUCEF_materials_shading" );
        shading->SetAttribute( "subsurfaceProfile", 2 );

        CAssetMaterialGraph graph;
        CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
        CORE::CString::StringVector problems;
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( material, graph, bindings, problems ) );
        CORE::CString problem;
        ASSERT_TRUE( graph.Validate( problem ) );
        ASSERT_TRUE( "translucent" == graph.blend );

        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( EvaluateOutput( graph, "opacity", out, width ) && Near( 0.75f, out[ 0 ] ) );         // 1 - the transmission
        ASSERT_TRUE( EvaluateOutput( graph, "refraction", out, width ) && Near( 1.5f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "specular", out, width ) && Near( 0.5f, out[ 0 ] ) );         // ior 1.5: f0 0.04, 0.04 / 0.08
        ASSERT_TRUE( EvaluateOutput( graph, "thickness", out, width ) && Near( 0.2f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "transmissionTint", out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.5f, out[ 0 ] ) && Near( 1.0f, out[ 1 ] ) );                                  // colour ^ ( thickness / distance ) with 1
        ASSERT_TRUE( EvaluateOutput( graph, "anisotropy", out, width ) && Near( 0.4f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "tangent", out, width ) && 3 == width && Near( 1.0f, out[ 0 ] ) );
        ASSERT_TRUE( EvaluateOutput( graph, "diffusionProfile", out, width ) && Near( 2.0f, out[ 0 ] ) );

        // a sheen colour switches to the cloth model and the sheen roughness is reported as without counterpart
        CAssetMaterial velvet;
        CORE::CDataNode* sheen = AddExtension( velvet, "KHR_materials_sheen" );
        CORE::CDataNode::TVariantVector colour;
        colour.push_back( CORE::CVariant( 0.8f ) ); colour.push_back( CORE::CVariant( 0.1f ) ); colour.push_back( CORE::CVariant( 0.1f ) );
        sheen->SetValuesOfChildByName( "sheenColorFactor", colour );
        sheen->SetAttribute( "sheenRoughnessFactor", 0.5f );
        CAssetMaterialGraph velvetGraph;
        problems.clear();
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( velvet, velvetGraph, bindings, problems ) && velvetGraph.Validate( problem ) );
        ASSERT_TRUE( "cloth" == velvetGraph.shadingModel && !problems.empty() );
        ASSERT_TRUE( EvaluateOutput( velvetGraph, "subsurfaceColor", out, width ) && Near( 0.8f, out[ 0 ] ) );

        // the blend extension and the alpha mode
        CAssetMaterial blended;
        blended.m_alphaMode = ALPHAMODE_MASK;
        blended.m_alphaCutoff = 0.3f;
        AddExtension( blended, "GUCEF_materials_blend" )->SetAttribute( "mode", "additive" );
        CAssetMaterialGraph blendedGraph;
        problems.clear();
        ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( blended, blendedGraph, bindings, problems ) && blendedGraph.Validate( problem ) );
        ASSERT_TRUE( "additive" == blendedGraph.blend && Near( 0.3f, blendedGraph.opacityMaskClip ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the template graph of the parallax and detail extensions validates and binds the textures" )
    try
    {
        for ( UInt32 mode=0; mode<2; ++mode )
        {
            CAssetMaterial material;
            material.m_baseColorTexture = CAssetTextureReference( 1 );
            material.m_normalTexture = CAssetTextureReference( 2 );
            CORE::CDataNode* parallax = AddExtension( material, "GUCEF_materials_parallax" );
            parallax->SetAttribute( "texture", 5 );
            parallax->SetAttribute( "scale", 0.04f );
            parallax->SetAttribute( "mode", 0 == mode ? "offset" : "occlusion" );
            CORE::CDataNode* detail = AddExtension( material, "GUCEF_materials_detail" );
            AddTextureInfo( detail, "albedoTexture", 7 );
            AddTextureInfo( detail, "normalTexture", 8 );
            AddTextureInfo( detail, "maskTexture", 9 );

            CAssetMaterialGraph graph;
            CMaterialGraphTemplateBuilder::TTextureBindingVector bindings;
            CORE::CString::StringVector problems;
            ASSERT_TRUE( CMaterialGraphTemplateBuilder::Build( material, graph, bindings, problems ) );
            CORE::CString problem;
            ASSERT_TRUE( graph.Validate( problem ) );
            ASSERT_TRUE( HasBinding( bindings, "ParallaxTexture", 5 ) && HasBinding( bindings, "BaseColorTexture", 1 ) && HasBinding( bindings, "NormalTexture", 2 ) );
            ASSERT_TRUE( HasBinding( bindings, "DetailAlbedoTexture", 7 ) && HasBinding( bindings, "DetailNormalTexture", 8 ) && HasBinding( bindings, "DetailMaskTexture", 9 ) );
            Float32 out[ 4 ];
            UInt32 width = 0;
            ASSERT_TRUE( EvaluateOutput( graph, "baseColor", out, width ) && 3 == width );
            ASSERT_TRUE( EvaluateOutput( graph, "normal", out, width ) && 3 == width );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: an IES file in LM-63 text reads as relative candela over the angles" )
    try
    {
        CAssetLightProfile profile;
        CORE::CString problem;
        ASSERT_TRUE( CIesProfileReader::Read( SymmetricIes, profile, problem ) );
        ASSERT_TRUE( 5 == profile.verticalAngles.size() && Near( 1000.0f, profile.maxCandela ) && Near( 1000.0f, profile.lumens ) );
        ASSERT_TRUE( IsSymmetricProfile( profile ) );
        ASSERT_TRUE( profile.IsValid( problem ) );

        // 360 degrees with two columns of the same shape: the horizontal angle matters and wraps
        CAssetLightProfile full;
        ASSERT_TRUE( CIesProfileReader::Read( FullIes, full, problem ) );
        ASSERT_TRUE( Near( 1.0f, full.Evaluate( 0.0f, 0.0f ) ) && Near( 0.5f, full.Evaluate( 0.0f, 90.0f ) ) && Near( 0.75f, full.Evaluate( 0.0f, 45.0f ) ) );
        ASSERT_TRUE( Near( 0.75f, full.Evaluate( 0.0f, 315.0f ) ) && Near( 1.0f, full.Evaluate( 0.0f, 360.0f ), 1e-3f ) && Near( 0.0f, full.Evaluate( 90.0f, 45.0f ) ) );

        // the candela multiplier scales the largest value, not the relative values
        CORE::CString doubled = SymmetricIes;
        doubled = doubled.ReplaceSubstr( "1 1000 1 5", "1 1000 2 5" );
        CAssetLightProfile twice;
        ASSERT_TRUE( CIesProfileReader::Read( doubled, twice, problem ) && Near( 2000.0f, twice.maxCandela ) && IsSymmetricProfile( twice ) );

        // text that is no photometry, and a candela list that stops early
        CAssetLightProfile bad;
        ASSERT_FALSE( CIesProfileReader::Read( "not a light profile", bad, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        problem = CORE::CString::Empty;
        ASSERT_FALSE( CIesProfileReader::Read( "IESNA:LM-63-2002\nTILT=NONE\n1 1000 1 5 1 1 2 0.1 0.1 0\n1 1 10\n0 45 90 135 180\n0\n1000 800\n", bad, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the profile of a light texture, and the light profile through Serialize and Deserialize" )
    try
    {
        const Float32 values[ 4 ] = { 0.0f, 0.5f, 1.0f, 2.0f };
        CAssetLightProfile profile;
        CORE::CString problem;
        ASSERT_TRUE( CIesProfileReader::FromTexture( values, 4, 1, 1500.0f, 3.0f, profile, problem ) );
        ASSERT_TRUE( Near( 6.0f, profile.maxCandela ) && Near( 1500.0f, profile.lumens ) && Near( 3.0f, profile.multiplier ) );
        ASSERT_TRUE( Near( 1.0f, profile.Evaluate( 22.5f, 0.0f ) ) && Near( 0.25f, profile.Evaluate( 112.5f, 0.0f ) ) && Near( 0.0f, profile.Evaluate( 157.5f, 0.0f ) ) );
        ASSERT_FALSE( CIesProfileReader::FromTexture( values, 0, 1, 1.0f, 1.0f, profile, problem ) );

        CAssetLightProfile source;
        ASSERT_TRUE( CIesProfileReader::Read( FullIes, source, problem ) );
        CORE::CDataNode node( "profile", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( source.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetLightProfile back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( source.verticalAngles == back.verticalAngles && source.horizontalAngles == back.horizontalAngles && source.candela == back.candela );
        ASSERT_TRUE( Near( source.maxCandela, back.maxCandela ) && Near( source.Evaluate( 0.0f, 45.0f ), back.Evaluate( 0.0f, 45.0f ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: curves interpolate, extrapolate and survive Serialize and Deserialize" )
    try
    {
        CAssetCurve curve = MakeRamp();
        CORE::CString problem;
        ASSERT_TRUE( curve.IsValid( problem ) );
        ASSERT_TRUE( Near( 5.0f, curve.Evaluate( 0, 0.5f ) ) && Near( 10.0f, curve.Evaluate( 0, 1.0f ) ) && Near( 0.0f, curve.Evaluate( 0, -1.0f ) ) && Near( 10.0f, curve.Evaluate( 0, 3.0f ) ) );
        ASSERT_TRUE( Near( 0.0f, curve.Evaluate( 4, 0.5f ) ) );        // a channel that is not there

        // constant: the value of the left key holds until the next key
        CAssetCurve stepped = MakeRamp();
        stepped.channels[ 0 ].keys[ 0 ].interpolation = CAssetCurve::INTERPOLATION_CONSTANT;
        ASSERT_TRUE( Near( 0.0f, stepped.Evaluate( 0, 0.5f ) ) && Near( 10.0f, stepped.Evaluate( 0, 1.0f ) ) );

        // cubic with tangents of the slope reproduces the line; with flat tangents it eases
        CAssetCurve cubic = MakeRamp();
        cubic.channels[ 0 ].keys[ 0 ].interpolation = CAssetCurve::INTERPOLATION_CUBIC;
        ASSERT_TRUE( Near( 2.5f, cubic.Evaluate( 0, 0.25f ) ) && Near( 5.0f, cubic.Evaluate( 0, 0.5f ) ) );
        cubic.channels[ 0 ].keys[ 0 ].leaveTangent = cubic.channels[ 0 ].keys[ 1 ].arriveTangent = 0.0f;
        ASSERT_TRUE( Near( 5.0f, cubic.Evaluate( 0, 0.5f ) ) && cubic.Evaluate( 0, 0.25f ) < 2.5f && cubic.Evaluate( 0, 0.75f ) > 7.5f );

        // the extrapolation after the last key
        CAssetCurve extra = MakeRamp();
        extra.channels[ 0 ].postInfinity = CAssetCurve::EXTRAPOLATION_CYCLE;
        ASSERT_TRUE( Near( 5.0f, extra.Evaluate( 0, 1.5f ) ) );
        extra.channels[ 0 ].postInfinity = CAssetCurve::EXTRAPOLATION_CYCLEWITHOFFSET;
        ASSERT_TRUE( Near( 15.0f, extra.Evaluate( 0, 1.5f ) ) );
        extra.channels[ 0 ].postInfinity = CAssetCurve::EXTRAPOLATION_OSCILLATE;
        ASSERT_TRUE( Near( 7.5f, extra.Evaluate( 0, 1.25f ) ) );
        extra.channels[ 0 ].postInfinity = CAssetCurve::EXTRAPOLATION_LINEAR;
        ASSERT_TRUE( Near( 20.0f, extra.Evaluate( 0, 2.0f ) ) );
        extra.channels[ 0 ].preInfinity = CAssetCurve::EXTRAPOLATION_LINEAR;
        ASSERT_TRUE( Near( -10.0f, extra.Evaluate( 0, -1.0f ) ) );

        // a colour curve of constant channels, with and without alpha
        CAssetCurve colour;
        const Float32 channelValues[ 4 ] = { 0.5f, 0.25f, 0.75f, 0.4f };
        for ( UInt32 c=0; c<4; ++c )
        {
            CAssetCurve::SChannel channel;
            channel.keys.push_back( CAssetCurve::SKey( 0.0f, channelValues[ c ] ) );
            colour.channels.push_back( channel );
        }
        Float32 rgba[ 4 ];
        colour.EvaluateColour( 0.0f, rgba );
        ASSERT_TRUE( Near( 0.5f, rgba[ 0 ] ) && Near( 0.25f, rgba[ 1 ] ) && Near( 0.75f, rgba[ 2 ] ) && Near( 0.4f, rgba[ 3 ] ) );
        colour.channels.pop_back();
        colour.EvaluateColour( 0.0f, rgba );
        ASSERT_TRUE( Near( 0.75f, rgba[ 2 ] ) && Near( 1.0f, rgba[ 3 ] ) );

        // what is not a curve
        CAssetCurve twoChannels = MakeRamp();
        twoChannels.channels.push_back( twoChannels.channels[ 0 ] );
        ASSERT_FALSE( twoChannels.IsValid( problem ) );
        CAssetCurve descending = MakeRamp();
        descending.channels[ 0 ].keys[ 1 ].time = -1.0f;
        ASSERT_FALSE( descending.IsValid( problem ) );

        // the round trip with a weighted key, user tangents, extrapolation and the colour adjustments
        CAssetCurve source = MakeRamp();
        source.source = "unreal";
        source.channels[ 0 ].keys[ 0 ].interpolation = CAssetCurve::INTERPOLATION_CUBIC;
        source.channels[ 0 ].keys[ 0 ].tangentMode = CAssetCurve::TANGENTMODE_USER;
        source.channels[ 0 ].keys[ 0 ].weightMode = CAssetCurve::WEIGHTMODE_BOTH;
        source.channels[ 0 ].keys[ 0 ].arriveWeight = 0.3f;
        source.channels[ 0 ].keys[ 0 ].leaveWeight = 0.4f;
        source.channels[ 0 ].postInfinity = CAssetCurve::EXTRAPOLATION_OSCILLATE;
        source.adjust.hue = 30.0f;
        CORE::CDataNode node( "curve", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( source.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetCurve back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( "Ramp" == back.name && "unreal" == back.source && 1 == back.channels.size() && 2 == back.channels[ 0 ].keys.size() );
        const CAssetCurve::SKey& key = back.channels[ 0 ].keys[ 0 ];
        ASSERT_TRUE( CAssetCurve::INTERPOLATION_CUBIC == key.interpolation && CAssetCurve::TANGENTMODE_USER == key.tangentMode && CAssetCurve::WEIGHTMODE_BOTH == key.weightMode );
        ASSERT_TRUE( Near( 0.3f, key.arriveWeight ) && Near( 0.4f, key.leaveWeight ) && CAssetCurve::EXTRAPOLATION_OSCILLATE == back.channels[ 0 ].postInfinity && Near( 30.0f, back.adjust.hue ) );
        ASSERT_TRUE( Near( source.Evaluate( 0, 0.3f ), back.Evaluate( 0, 0.3f ) ) && Near( source.Evaluate( 0, 1.4f ), back.Evaluate( 0, 1.4f ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: subsurface profiles and parameter collections survive Serialize and Deserialize" )
    try
    {
        CAssetSubsurfaceProfile profile;
        CORE::CString problem;
        ASSERT_TRUE( profile.IsValid( problem ) );
        profile.name = "Skin";
        profile.meanFreePath[ 0 ] = 0.0012f;
        profile.ior = 1.38f;
        profile.transmissionMode = "thin";
        CORE::CDataNode node( "profile", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( profile.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetSubsurfaceProfile back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( "Skin" == back.name && "thin" == back.transmissionMode && Near( 1.38f, back.ior ) && Near( 0.0012f, back.meanFreePath[ 0 ], 1e-6f ) );
        ASSERT_TRUE( profile.HasSameValues( back ) );
        back.lobeMix = 0.2f;
        ASSERT_FALSE( profile.HasSameValues( back ) );
        CAssetSubsurfaceProfile invalid;
        invalid.transmissionMode = "sideways";
        ASSERT_FALSE( invalid.IsValid( problem ) );

        CAssetParameterCollection collection;
        collection.name = "Weather";
        collection.SetScalar( "Wetness", 0.4f );
        const Float32 wind[ 4 ] = { 1.0f, 0.0f, 0.5f, 3.0f };
        collection.SetVector( "Wind", wind );
        CORE::CDataNode collectionNode( "collection", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( collection.Serialize( collectionNode ) );
        CORE::CDataNode collectionParsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( collectionNode ), collectionParsed ) );
        CAssetParameterCollection collectionBack;
        ASSERT_TRUE( collectionBack.Deserialize( collectionParsed ) );
        Float32 scalar = 0.0f, vector[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( collectionBack.GetScalar( "Wetness", scalar ) && Near( 0.4f, scalar ) && collectionBack.GetVector( "Wind", vector ) && Near( 3.0f, vector[ 3 ] ) );
        ASSERT_FALSE( collectionBack.GetScalar( "Wind", scalar ) );
        collectionBack.SetScalar( "Wind", 1.0f );
        ASSERT_FALSE( collectionBack.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the DDS writer makes an RGBA16F file that gucefIMAGE reads back" )
    try
    {
        const Float32 pixels[ 8 ] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f };
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( CDdsImageWriter::ToBuffer( 2, 1, pixels, bytes ) );
        const UInt8* data = static_cast< const UInt8* >( bytes.GetConstBufferPtr() );
        ASSERT_TRUE( bytes.GetDataSize() > 128 && 'D' == data[ 0 ] && 'D' == data[ 1 ] && 'S' == data[ 2 ] && ' ' == data[ 3 ] );

        CORE::CDynamicBufferAccess access( bytes );
        IMAGE::CDdsFile dds;
        ASSERT_TRUE( dds.Load( access ) );
        ASSERT_TRUE( 2 == dds.GetWidth() && 1 == dds.GetHeight() && IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat() );
        const UInt8* level = dds.GetLevelData( 0, 0 );
        ASSERT_TRUE( GUCEF_NULL != level );
        // 1.0 as an IEEE half is 0x3C00; the bytes are little endian: pixel 0 is red, pixel 1 is green
        ASSERT_TRUE( 0x00 == level[ 0 ] && 0x3C == level[ 1 ] && 0x00 == level[ 2 ] && 0x00 == level[ 3 ] && 0x00 == level[ 5 ] && 0x3C == level[ 7 ] );
        ASSERT_TRUE( 0x3C == level[ 11 ] && 0x00 == level[ 9 ] && 0x3C == level[ 15 ] );

        // zero size and a missing pixel array are refused
        CORE::CDynamicBuffer none;
        ASSERT_FALSE( CDdsImageWriter::ToBuffer( 0, 1, pixels, none ) );
        ASSERT_FALSE( CDdsImageWriter::ToBuffer( 2, 1, GUCEF_NULL, none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the sidecar lists the profiles, collections and curves, the light carries its profile and function material, the summary counts them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials.push_back( CAssetMaterial() );
        scene.m_materials[ 1 ].m_name = "Gobo";
        scene.m_subsurfaceProfiles.push_back( CAssetSubsurfaceProfile() );
        scene.m_subsurfaceProfiles[ 0 ].name = "Skin";
        scene.m_lightProfiles.push_back( MakeLightProfile( "Lamp" ) );
        scene.m_parameterCollections.push_back( CAssetParameterCollection() );
        scene.m_parameterCollections[ 0 ].name = "Weather";
        scene.m_curves.push_back( MakeRamp() );
        scene.AddMaterialGraph( MakeGraph( "Flat", 0.5f ) );
        CAssetLight light;
        light.name = "Spot";
        light.lightProfile = 0;
        light.profileBrightness = 2.0f;
        light.lightFunctionMaterial = 1;
        scene.m_lights.push_back( light );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        GUCEF::vector< CAssetSubsurfaceProfile > profiles;
        GUCEF::vector< CAssetLightProfile > lightProfiles;
        GUCEF::vector< CAssetParameterCollection > collections;
        GUCEF::vector< CAssetCurve > curves;
        ASSERT_TRUE( CConversionSidecar::ReadSubsurfaceProfiles( parsed, profiles ) && 1 == profiles.size() && "Skin" == profiles[ 0 ].name );
        ASSERT_TRUE( CConversionSidecar::ReadLightProfiles( parsed, lightProfiles ) && 1 == lightProfiles.size() && Near( 500.0f, lightProfiles[ 0 ].maxCandela ) );
        ASSERT_TRUE( CConversionSidecar::ReadParameterCollections( parsed, collections ) && 1 == collections.size() && "Weather" == collections[ 0 ].name );
        ASSERT_TRUE( CConversionSidecar::ReadCurves( parsed, curves ) && 1 == curves.size() && Near( 5.0f, curves[ 0 ].Evaluate( 0, 0.5f ) ) );

        GUCEF::vector< CAssetLight > lights;
        ASSERT_TRUE( CConversionSidecar::ReadLights( parsed, lights ) && 1 == lights.size() );
        ASSERT_TRUE( 0 == lights[ 0 ].lightProfile && Near( 2.0f, lights[ 0 ].profileBrightness ) && 1 == lights[ 0 ].lightFunctionMaterial );
        const CORE::CDataNode* lightList = parsed.FindChild( "lights" );
        ASSERT_TRUE( GUCEF_NULL != lightList && "Gobo" == lightList->GetFirstChild()->GetAttributeValueOrChildValueByName( "lightFunctionMaterialName" ).AsString() );

        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 1 == summary->GetAttributeValueOrChildValueByName( "subsurfaceProfiles" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 1 == summary->GetAttributeValueOrChildValueByName( "lightProfiles" ).AsUInt32( 0 ) && 1 == summary->GetAttributeValueOrChildValueByName( "parameterCollections" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 1 == summary->GetAttributeValueOrChildValueByName( "curves" ).AsUInt32( 0 ) && 1 == summary->GetAttributeValueOrChildValueByName( "materialGraphs" ).AsUInt32( 0 ) );

        // a scene without them writes no list, a light without them no new member
        CAssetScene plain;
        plain.AddNode( "Root" );
        plain.m_lights.push_back( CAssetLight() );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "subsurfaceProfiles" ) && GUCEF_NULL == plainSidecar.FindChild( "lightProfiles" ) );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "parameterCollections" ) && GUCEF_NULL == plainSidecar.FindChild( "curves" ) );
        const CORE::CDataNode* plainLight = plainSidecar.FindChild( "lights" )->GetFirstChild();
        ASSERT_FALSE( plainLight->IsAttribute( "lightProfile" ) || plainLight->IsAttribute( "profileBrightness" ) || plainLight->IsAttribute( "lightFunctionMaterial" ) );
        ASSERT_FALSE( plainSidecar.FindChild( "summary" )->IsAttribute( "curves" ) );
        GUCEF::vector< CAssetCurve > none;
        ASSERT_TRUE( CConversionSidecar::ReadCurves( plainSidecar, none ) && none.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: removing unused materials, profiles and graphs renumbers what refers to them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.m_materials.resize( 3 );
        scene.m_materials[ 0 ].m_name = "Unused";
        scene.m_materials[ 1 ].m_name = "Gobo";
        scene.m_materials[ 2 ].m_name = "Skin";
        scene.m_subsurfaceProfiles.resize( 3 );
        scene.m_subsurfaceProfiles[ 0 ].name = "A";
        scene.m_subsurfaceProfiles[ 1 ].name = "B";
        scene.m_subsurfaceProfiles[ 2 ].name = "C";
        AddExtension( scene.m_materials[ 2 ], "GUCEF_materials_shading" )->SetAttribute( "subsurfaceProfile", 2 );
        scene.m_lightProfiles.push_back( MakeLightProfile( "Unlit" ) );
        scene.m_lightProfiles.push_back( MakeLightProfile( "Used" ) );
        CAssetLight light;
        light.lightProfile = 1;
        light.lightFunctionMaterial = 1;
        scene.m_lights.push_back( light );

        // the graph that gives the profile as the constant of its diffusionProfile output
        CAssetMaterialGraph graph;
        const Float32 profileIndex = 2.0f;
        graph.outputs[ "diffusionProfile" ] = graph.AddConstant( &profileIndex, 1 );
        scene.SetMaterialGraph( 2, graph );
        ASSERT_TRUE( 1 == scene.m_materialGraphs.size() );

        scene.m_meshes.resize( 1 );
        scene.m_meshes[ 0 ].subMeshes.resize( 1 );
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_materialIndex = 2;

        // materials: the one nothing uses goes, the light function material stays and its index follows
        ASSERT_TRUE( 1 == scene.RemoveUnusedMaterials() );
        ASSERT_TRUE( 2 == scene.m_materials.size() && "Gobo" == scene.m_materials[ 0 ].m_name && 0 == scene.m_lights[ 0 ].lightFunctionMaterial );
        // a replaced material is followed too
        scene.m_materials.push_back( CAssetMaterial() );
        scene.ReplaceMaterial( 0, 2 );
        ASSERT_TRUE( 2 == scene.m_lights[ 0 ].lightFunctionMaterial );

        // the profiles: only the ones that are named stay, and the names follow
        ASSERT_TRUE( 2 == scene.RemoveUnusedSubsurfaceProfiles() );
        ASSERT_TRUE( 1 == scene.m_subsurfaceProfiles.size() && "C" == scene.m_subsurfaceProfiles[ 0 ].name );
        ASSERT_TRUE( 0 == scene.m_materials[ 1 ].m_extensions.FindChild( "GUCEF_materials_shading" )->GetAttributeValueOrChildValueByName( "subsurfaceProfile" ).AsInt32( -1 ) );
        const CAssetMaterialGraph::SNode& constant = scene.m_materialGraphs[ 0 ].nodes[ scene.m_materialGraphs[ 0 ].outputs[ "diffusionProfile" ] ];
        CORE::CDataNode::TVariantVector values;
        const bool haveValues = constant.attributes.GetValuesOfChildByName( "value", values );
        ASSERT_TRUE( haveValues && 1 == values.size() && Near( 0.0f, values[ 0 ].AsFloat32( -1.0f ) ) );
        ASSERT_TRUE( 1 == scene.RemoveUnusedLightProfiles() && 1 == scene.m_lightProfiles.size() && "Used" == scene.m_lightProfiles[ 0 ].name && 0 == scene.m_lights[ 0 ].lightProfile );
        ASSERT_TRUE( 0 == scene.RemoveUnusedSubsurfaceProfiles() && 0 == scene.RemoveUnusedLightProfiles() );

        // the graphs: a graph that renders the same is one graph, one that no material names goes
        scene.SetMaterialGraph( 0, MakeGraph( "A", 0.4f ) );
        scene.SetMaterialGraph( 1, MakeGraph( "B", 0.4f ) );
        ASSERT_TRUE( 2 == scene.m_materialGraphs.size() );
        ASSERT_TRUE( scene.m_materials[ 0 ].m_extensions.FindChild( "GUCEF_material_graph" )->GetAttributeValueOrChildValueByName( "hash" ).AsString() ==
                     scene.m_materials[ 1 ].m_extensions.FindChild( "GUCEF_material_graph" )->GetAttributeValueOrChildValueByName( "hash" ).AsString() );
        scene.AddMaterialGraph( MakeGraph( "Orphan", 0.9f ) );
        ASSERT_TRUE( 3 == scene.m_materialGraphs.size() );                       // the graph of the profile is named by no material any more
        ASSERT_TRUE( 2 == scene.RemoveUnusedMaterialGraphs() && 1 == scene.m_materialGraphs.size() );
        ASSERT_FALSE( scene.SetMaterialGraph( 99, MakeGraph( "Nowhere", 0.1f ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: the graph exporter writes the graph files, names them in the extensions and makes the template graphs when asked" )
    try
    {
        const CORE::CString folder = "work/materialgraphs";
        MakeWorkFolder( "materialgraphs" );
        CConversionReport report;
        report.SelectAsset( "props/crate.stub" );

        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.m_materials.resize( 2 );
        scene.m_materials[ 0 ].m_name = "Flat";
        scene.m_materials[ 1 ].m_name = "Coated";
        scene.SetMaterialGraph( 0, MakeGraph( "Flat", 0.5f ) );
        scene.m_textures.resize( 5 );
        scene.m_materials[ 1 ] = MakeCoatedMaterial();
        ASSERT_TRUE( CMaterialGraphExporter::AppliesTo( scene ) );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, folder, "props/crate.stub", report ) );

        const CORE::CString hash = scene.m_materialGraphs[ 0 ].GetHash();
        const CORE::CString path = CMaterialGraphExporter::GetGraphPath( folder, "props/crate.stub", hash );
        ASSERT_TRUE( path.EndsWith( hash + ".gupmatgraph.json" ) );
        const CORE::CDataNode* extension = scene.m_materials[ 0 ].m_extensions.FindChild( "GUCEF_material_graph" );
        ASSERT_TRUE( GUCEF_NULL != extension && path == extension->GetAttributeValueOrChildValueByName( "graph" ).AsString() && hash == extension->GetAttributeValueOrChildValueByName( "hash" ).AsString() );
        ASSERT_FALSE( ReadVfsText( path ).IsNULLOrEmpty() );
        CORE::CDataNode loaded;
        ASSERT_TRUE( CDataFileCodec::Load( path, loaded ) );
        CAssetMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( loaded ) && hash == back.GetHash() );

        // the coated material has no graph unless the asset asks for the template graphs
        ASSERT_TRUE( GUCEF_NULL == scene.m_materials[ 1 ].m_extensions.FindChild( "GUCEF_material_graph" ) );
        scene.m_settings.SetAttribute( "materialGraphTemplates", true );
        ASSERT_TRUE( CMaterialGraphExporter::Export( scene, folder, "props/crate.stub", report ) );
        const CORE::CDataNode* coated = scene.m_materials[ 1 ].m_extensions.FindChild( "GUCEF_material_graph" );
        ASSERT_TRUE( GUCEF_NULL != coated && 2 == scene.m_materialGraphs.size() );
        const CORE::CDataNode* bindings = coated->FindChild( "textureBindings" );
        ASSERT_TRUE( GUCEF_NULL != bindings && GUCEF_NULL != bindings->GetFirstChild() );
        ASSERT_FALSE( ReadVfsText( coated->GetAttributeValueOrChildValueByName( "graph" ).AsString() ).IsNULLOrEmpty() );

        // a graph that does not validate is an error and no file
        CAssetScene broken;
        broken.AddNode( "Root" );
        broken.m_materials.resize( 1 );
        CAssetMaterialGraph invalid = MakeGraph( "Broken", 0.5f );
        invalid.domain = "nonsense";
        broken.SetMaterialGraph( 0, invalid );
        ASSERT_FALSE( CMaterialGraphExporter::Export( broken, folder, "props/broken.stub", report ) );
        ASSERT_TRUE( ReadVfsText( CMaterialGraphExporter::GetGraphPath( folder, "props/broken.stub", invalid.GetHash() ) ).IsNULLOrEmpty() );

        // a scene without graphs and without the setting is left alone
        CAssetScene empty;
        ASSERT_FALSE( CMaterialGraphExporter::AppliesTo( empty ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material data: RemoveUnusedTextures keeps the textures the graph binds and remaps the textureBindings" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        for ( UInt32 i=0; i<5; ++i )
        {
            CAssetTexture texture;
            texture.m_name = "T" + CORE::UInt32ToString( i );
            scene.m_textures.push_back( texture );
        }
        scene.m_materials.resize( 1 );
        scene.m_materials[ 0 ].m_baseColorTexture = CAssetTextureReference( 1 );
        scene.SetMaterialGraph( 0, MakeGraph( "Bound", 0.5f ) );
        CORE::CDataNode* extension = scene.m_materials[ 0 ].m_extensions.FindChild( "GUCEF_material_graph" );
        CORE::CDataNode* list = extension->AddChild( "textureBindings", GUCEF_DATATYPE_ARRAY );
        const char* const names[ 3 ] = { "Detail", "Mask", "Missing" };
        const Int32 indices[ 3 ] = { 3, 1, 9 };         // 9 is no texture of the scene
        for ( UInt32 b=0; b<3; ++b )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "name", names[ b ] );
            entry->SetAttribute( "texture", indices[ b ] );
        }
        GUCEF::vector< Int32 > bound;
        scene.m_materials[ 0 ].GetGraphTextureIndices( bound );
        ASSERT_TRUE( 3 == bound.size() && 3 == bound[ 0 ] && 1 == bound[ 1 ] && 9 == bound[ 2 ] );

        // textures 0, 2 and 4 are used by nothing; 3 only by the graph
        ASSERT_TRUE( 3 == scene.RemoveUnusedTextures() );
        ASSERT_TRUE( 2 == scene.m_textures.size() && "T1" == scene.m_textures[ 0 ].m_name && "T3" == scene.m_textures[ 1 ].m_name );
        ASSERT_TRUE( 0 == scene.m_materials[ 0 ].m_baseColorTexture.textureIndex );
        scene.m_materials[ 0 ].GetGraphTextureIndices( bound );
        ASSERT_TRUE( 2 == bound.size() && 1 == bound[ 0 ] && 0 == bound[ 1 ] );        // the binding to no texture is gone
        const CORE::CDataNode* first = scene.m_materials[ 0 ].m_extensions.FindChild( "GUCEF_material_graph" )->FindChild( "textureBindings" )->GetFirstChild();
        ASSERT_TRUE( "Detail" == first->GetAttributeValueOrChildValueByName( "name" ).AsString() );

        // the bindings survive Serialize and Deserialize and the remap reads them back
        CORE::CDataNode node;
        ASSERT_TRUE( scene.m_materials[ 0 ].Serialize( node ) );
        CAssetMaterial back;
        ASSERT_TRUE( back.Deserialize( node ) );
        GUCEF::vector< Int32 > map;
        map.push_back( 5 );
        map.push_back( 6 );
        back.RemapGraphTextureIndices( map );
        back.GetGraphTextureIndices( bound );
        ASSERT_TRUE( 2 == bound.size() && 6 == bound[ 0 ] && 5 == bound[ 1 ] );

        // a material without a graph has no graph textures; the remap leaves it alone
        CAssetMaterial plain;
        plain.RemapGraphTextureIndices( map );
        plain.GetGraphTextureIndices( bound );
        ASSERT_TRUE( bound.empty() && GUCEF_NULL == plain.m_extensions.FindChild( "GUCEF_material_graph" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical materials: defaults, validation, Serialize and Deserialize, the kind of the cooked file" )
    try
    {
        CAssetPhysicalMaterial material;
        CORE::CString problem;
        ASSERT_TRUE( material.IsValid( problem ) );
        ASSERT_TRUE( Near( 0.7f, material.dynamicFriction ) && Near( 0.7f, material.staticFriction ) && Near( 0.3f, material.restitution ) && Near( 1000.0f, material.density ) );
        ASSERT_TRUE( "average" == material.frictionCombine && "average" == material.restitutionCombine && material.surfaceType.IsNULLOrEmpty() );

        material.name = "Ice";
        material.source = "unreal";
        material.staticFriction = 0.1f;
        material.dynamicFriction = 0.05f;
        material.restitution = 0.0f;
        material.density = 917.0f;
        material.frictionCombine = "minimum";
        material.restitutionCombine = "maximum";
        material.surfaceType = "SurfaceType3";
        CORE::CDataNode node( "material", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( material.Serialize( node ) );
        ASSERT_TRUE( "gupphysmat" == node.GetAttributeValueOrChildValueByName( "format" ).AsString() );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetPhysicalMaterial back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( "Ice" == back.name && "unreal" == back.source && "SurfaceType3" == back.surfaceType && "minimum" == back.frictionCombine && "maximum" == back.restitutionCombine );
        ASSERT_TRUE( Near( 0.1f, back.staticFriction ) && Near( 0.05f, back.dynamicFriction ) && Near( 917.0f, back.density ) );
        ASSERT_TRUE( material.HasSameValues( back ) );
        back.restitution = 0.5f;
        ASSERT_FALSE( material.HasSameValues( back ) );

        // a document without members is the default material
        CORE::CDataNode empty( "material", GUCEF_DATATYPE_OBJECT );
        CAssetPhysicalMaterial fromEmpty;
        ASSERT_TRUE( fromEmpty.Deserialize( empty ) && fromEmpty.HasSameValues( CAssetPhysicalMaterial() ) );

        CAssetPhysicalMaterial invalid;
        invalid.frictionCombine = "sideways";
        ASSERT_FALSE( invalid.IsValid( problem ) );
        invalid = CAssetPhysicalMaterial();
        invalid.density = -1.0f;
        ASSERT_FALSE( invalid.IsValid( problem ) );
        invalid = CAssetPhysicalMaterial();
        invalid.restitutionCombine = "multiply";
        ASSERT_TRUE( invalid.IsValid( problem ) );

        // "<name>.gupphysmat.<codec>" is a physical material for every codec
        CAssetKindRegistry kinds;
        ASSERT_TRUE( ASSETKIND_PHYSICAL_MATERIAL == kinds.GetKindOfPath( "ground/Ice.gupphysmat.json" ) && ASSETKIND_PHYSICAL_MATERIAL == kinds.GetKindOfPath( "Ice.gupphysmat.dnc" ) );
        ASSERT_TRUE( "physicalmaterial" == CAssetKindRegistry::GetKindId( ASSETKIND_PHYSICAL_MATERIAL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical materials: the sidecar lists them and the colliders name them, a scene without them writes nothing new, the summary counts them" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        CAssetPhysicalMaterial wood;
        wood.name = "Wood";
        CAssetPhysicalMaterial rubber;
        rubber.name = "Rubber";
        rubber.restitution = 0.9f;
        scene.m_physicalMaterials.push_back( wood );
        scene.m_physicalMaterials.push_back( rubber );
        CAssetCollider named;
        named.name = "Body";
        named.physicalMaterial = 1;
        CAssetCollider plainCollider;
        plainCollider.name = "Trigger";
        scene.m_nodes[ root ].colliders.push_back( named );
        scene.m_nodes[ root ].colliders.push_back( plainCollider );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        CAssetPhysicalMaterial::TPhysicalMaterialVector materials;
        ASSERT_TRUE( CConversionSidecar::ReadPhysicalMaterials( parsed, materials ) && 2 == materials.size() );
        ASSERT_TRUE( "Rubber" == materials[ 1 ].name && Near( 0.9f, materials[ 1 ].restitution ) && scene.m_physicalMaterials[ 0 ].HasSameValues( materials[ 0 ] ) );
        const CORE::CDataNode* colliders = parsed.FindChild( "colliders" );
        ASSERT_TRUE( GUCEF_NULL != colliders && 2 == colliders->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* first = colliders->GetFirstChild();
        ASSERT_TRUE( 1 == first->GetAttributeValueOrChildValueByName( "physicalMaterial" ).AsInt32( -1 ) );
        ASSERT_FALSE( colliders->GetLastChild()->IsAttribute( "physicalMaterial" ) );
        ASSERT_TRUE( 2 == parsed.FindChild( "summary" )->GetAttributeValueOrChildValueByName( "physicalMaterials" ).AsUInt32( 0 ) );

        // without physical materials: no list, no collider member, no summary member
        CAssetScene plain;
        const UInt32 plainRoot = plain.AddNode( "Root" );
        plain.m_nodes[ plainRoot ].colliders.push_back( plainCollider );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "physicalMaterials" ) );
        ASSERT_FALSE( plainSidecar.FindChild( "colliders" )->GetFirstChild()->IsAttribute( "physicalMaterial" ) );
        ASSERT_FALSE( plainSidecar.FindChild( "summary" )->IsAttribute( "physicalMaterials" ) );
        CAssetPhysicalMaterial::TPhysicalMaterialVector none;
        ASSERT_TRUE( CConversionSidecar::ReadPhysicalMaterials( plainSidecar, none ) && none.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
