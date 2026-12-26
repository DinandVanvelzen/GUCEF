/*
 *  AssetConverterLib_TestApp: Tests of the baked lighting classes of the intermediate model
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H
#include "AssetConverterLib_CAssetBakedLighting.h"
#define ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H
#endif /* ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestBakedLighting.h"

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

/** +X right, +Z up, +Y forward, centimetres: a rotation of the axes of glTF; (x, y, z) cm is (x, z, -y) / 100 m */
MATH::CCoordinateSystem
MakeRotatedSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_POSITIVE_Y, 100.0 );
}

CAssetLightmapPage
MakePage( void )
{
    CAssetLightmapPage page;
    page.m_encoding = CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL;
    page.m_file = "baked/Lightmap-0_comp_light.dds";
    page.m_directionFile = "baked/Lightmap-0_comp_dir.png";
    page.m_skyOcclusionFile = "baked/sky0.png";
    page.m_aoMaskFile = "baked/ao0.png";
    page.m_width = 512;
    page.m_height = 256;
    return page;
}

CAssetLightmapBinding
MakeBinding( Int32 node, Int32 instanceBatch )
{
    CAssetLightmapBinding binding;
    binding.node = node;
    binding.instanceBatch = instanceBatch;
    binding.lod = 2;
    binding.page = 1;
    binding.scaleBias[ 0 ] = 0.5f; binding.scaleBias[ 1 ] = 0.25f; binding.scaleBias[ 2 ] = 0.125f; binding.scaleBias[ 3 ] = 0.75f;
    binding.uvSet = 2;
    for ( UInt32 i=0; i<4; ++i )
        for ( UInt32 j=0; j<4; ++j )
        {
            binding.coefficientScale[ i ][ j ] = 1.0f + (Float32) ( i * 4 + j ) * 0.5f;
            binding.coefficientAdd[ i ][ j ] = -0.25f * (Float32) ( i + j );
        }
    binding.shadowPage = 0;
    binding.shadowScaleBias[ 0 ] = 0.5f; binding.shadowScaleBias[ 1 ] = 0.5f; binding.shadowScaleBias[ 2 ] = 0.5f; binding.shadowScaleBias[ 3 ] = 0.0f;
    binding.shadowChannelLight[ 0 ] = 3; binding.shadowChannelLight[ 1 ] = -1; binding.shadowChannelLight[ 2 ] = 7; binding.shadowChannelLight[ 3 ] = -1;
    binding.invPenumbraSize[ 0 ] = 4.0f; binding.invPenumbraSize[ 1 ] = 0.0f; binding.invPenumbraSize[ 2 ] = 2.5f; binding.invPenumbraSize[ 3 ] = 1.0f;
    binding.usesProbes = true;
    if ( instanceBatch >= 0 )
    {
        for ( UInt32 i=0; i<8; ++i )
            binding.instanceBiases.push_back( (Float32) i * 0.125f );
    }
    return binding;
}

bool
SameBinding( const CAssetLightmapBinding& a, const CAssetLightmapBinding& b )
{
    if ( a.node != b.node || a.instanceBatch != b.instanceBatch || a.lod != b.lod || a.page != b.page || a.uvSet != b.uvSet ||
         a.shadowPage != b.shadowPage || a.usesProbes != b.usesProbes )
        return false;
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( a.scaleBias[ i ] != b.scaleBias[ i ] || a.shadowScaleBias[ i ] != b.shadowScaleBias[ i ] ||
             a.shadowChannelLight[ i ] != b.shadowChannelLight[ i ] || a.invPenumbraSize[ i ] != b.invPenumbraSize[ i ] )
            return false;
        for ( UInt32 j=0; j<4; ++j )
            if ( a.coefficientScale[ i ][ j ] != b.coefficientScale[ i ][ j ] || a.coefficientAdd[ i ][ j ] != b.coefficientAdd[ i ][ j ] )
                return false;
    }
    return true;
}

CAssetReflectionProbe
MakeProbe( Int32 node )
{
    CAssetReflectionProbe probe;
    probe.node = node;
    probe.shape = CAssetReflectionProbe::SHAPE_BOX;
    probe.influenceRadius = 300.0f;
    probe.boxExtents[ 0 ] = 400.0f; probe.boxExtents[ 1 ] = 200.0f; probe.boxExtents[ 2 ] = 600.0f;
    probe.boxOffset[ 0 ] = 10.0f; probe.boxOffset[ 1 ] = 20.0f; probe.boxOffset[ 2 ] = 30.0f;
    probe.blendDistance = 50.0f;
    probe.boxProjection = true;
    probe.captureOffset[ 0 ] = -1.0f; probe.captureOffset[ 1 ] = 2.0f; probe.captureOffset[ 2 ] = -3.0f;
    probe.intensity = 1.5f;
    probe.averageBrightness = 0.4f;
    probe.priority = 5;
    probe.cubeFile = "baked/probe0.dds";
    probe.mips = CAssetReflectionProbe::MIPS_FILAMENT;
    probe.prefiltered = true;
    return probe;
}

/** Two tetrahedra over 5 probes, matrices of known barycentric mapping: bary = M3 x + t */
CAssetLightProbeField
MakeTetraField( void )
{
    CAssetLightProbeField field;
    field.kind = CAssetLightProbeField::KIND_TETRAHEDRA;
    field.sourceAxes = "unity";
    const Float32 points[ 5 ][ 3 ] = { { 0.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f }, { 0.0f, 200.0f, 0.0f }, { 0.0f, 0.0f, 300.0f }, { 100.0f, 200.0f, 300.0f } };
    for ( UInt32 p=0; p<5; ++p )
    {
        for ( UInt32 c=0; c<3; ++c )
            field.positions.push_back( points[ p ][ c ] );
        for ( UInt32 c=0; c<27; ++c )
            field.sh.push_back( (Float32) ( p * 27 + c ) );
    }
    const Int32 cells[ 16 ] = { 0, 1, 2, 3, -1, 1, -1, -1,    1, 2, 3, 4, 0, -1, -1, -1 };
    for ( UInt32 i=0; i<16; ++i )
        field.tetrahedra.push_back( cells[ i ] );
    // cell 0: origin p0, bary x = x / 100, y = y / 200, z = z / 300; the matrix of the second cell is arbitrary
    const Float32 m0[ 12 ] = { 0.01f, 0.0f, 0.0f, 0.0f,   0.0f, 0.005f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f / 300.0f, 0.0f };
    const Float32 m1[ 12 ] = { 0.5f, 0.25f, 0.125f, 1.0f,   0.0f, 1.0f, 2.0f, -1.0f,   3.0f, 0.0f, 0.5f, 0.5f };
    for ( UInt32 i=0; i<12; ++i )
        field.tetraMatrices.push_back( m0[ i ] );
    for ( UInt32 i=0; i<12; ++i )
        field.tetraMatrices.push_back( m1[ i ] );
    field.hullRays.push_back( 0.0f ); field.hullRays.push_back( 100.0f ); field.hullRays.push_back( 200.0f );
    return field;
}

CAssetLightProbeField
MakeGridField( void )
{
    CAssetLightProbeField field;
    field.kind = CAssetLightProbeField::KIND_GRID;
    field.sourceAxes = "scene";
    field.gridDims[ 0 ] = 2; field.gridDims[ 1 ] = 1; field.gridDims[ 2 ] = 3;
    field.boundsMin[ 0 ] = 0.0f; field.boundsMin[ 1 ] = 10.0f; field.boundsMin[ 2 ] = -100.0f;
    field.boundsMax[ 0 ] = 100.0f; field.boundsMax[ 1 ] = 20.0f; field.boundsMax[ 2 ] = 200.0f;
    for ( UInt32 p=0; p<6; ++p )
    {
        field.positions.push_back( (Float32) p ); field.positions.push_back( 2.0f * (Float32) p ); field.positions.push_back( -3.0f * (Float32) p );
        for ( UInt32 c=0; c<27; ++c )
            field.sh.push_back( 0.5f );
    }
    return field;
}

CAssetBakedLighting
MakeBakedLighting( void )
{
    CAssetBakedLighting baked;
    baked.source = "unity";
    baked.pages.push_back( MakePage() );
    baked.pages.push_back( CAssetLightmapPage() );
    baked.bindings.push_back( MakeBinding( 1, -1 ) );
    baked.bindings.push_back( MakeBinding( -1, 0 ) );
    baked.reflectionProbes.push_back( MakeProbe( 2 ) );
    baked.probeFields.push_back( MakeTetraField() );
    baked.reflectionIntensity = 0.75f;
    baked.notConverted.SetAttribute( "enlighten", true );
    return baked;
}

/** The text of a node as the sidecar writes it and the node as it comes back from that text */
bool
ThroughJson( const CORE::CDataNode& node, CORE::CDataNode& result )
{
    return CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), result );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetBakedLightingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "BakedLighting: a new model is empty, the defaults are identity and the enums have names" )
    try
    {
        CAssetBakedLighting baked;
        ASSERT_TRUE( baked.IsEmpty() && 1.0f == baked.reflectionIntensity );
        CAssetLightmapBinding binding;
        ASSERT_TRUE( -1 == binding.node && -1 == binding.instanceBatch && -1 == binding.page && -1 == binding.shadowPage && 1 == binding.uvSet );
        ASSERT_TRUE( 1.0f == binding.scaleBias[ 0 ] && 0.0f == binding.scaleBias[ 3 ] && 1.0f == binding.coefficientScale[ 3 ][ 3 ] && 0.0f == binding.coefficientAdd[ 2 ][ 1 ] );
        ASSERT_TRUE( -1 == binding.shadowChannelLight[ 2 ] && !binding.usesProbes && binding.instanceBiases.empty() );
        for ( UInt32 e=0; e<6; ++e )
        {
            CAssetLightmapPage::EEncoding encoding = CAssetLightmapPage::ENCODING_LINEAR;
            ASSERT_TRUE( CAssetLightmapPage::FindEncoding( CAssetLightmapPage::GetEncodingName( (CAssetLightmapPage::EEncoding) e ), encoding ) && (UInt32) encoding == e );
        }
        CAssetLightmapPage::EEncoding unknown = CAssetLightmapPage::ENCODING_LINEAR;
        ASSERT_FALSE( CAssetLightmapPage::FindEncoding( "nonsense", unknown ) );
        ASSERT_TRUE( CORE::CString( "box" ) == CAssetReflectionProbe::GetShapeName( CAssetReflectionProbe::SHAPE_BOX ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == CAssetReflectionProbe::GetMipConventionName( CAssetReflectionProbe::MIPS_UNITY ) );
        ASSERT_TRUE( CORE::CString( "grid" ) == CAssetLightProbeField::GetKindName( CAssetLightProbeField::KIND_GRID ) );

        // a scene without baked lighting, a mesh without lightmap facts, a light that is realtime, an environment without an ambient probe
        CAssetMesh mesh;
        ASSERT_TRUE( -1 == mesh.lightmapUvSet && 0 == mesh.lightmapResolution && !mesh.lightmapUvGenerated && !mesh.HasLightmapFacts() );
        CAssetLight light;
        ASSERT_TRUE( CAssetLight::BAKEMODE_REALTIME == light.bakeMode && -1 == light.shadowChannel );
        CAssetEnvironment environment;
        ASSERT_TRUE( !environment.hasAmbientSH && environment.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: every class writes and reads back all its facts, also through JSON text" )
    try
    {
        CAssetLightmapPage page = MakePage();
        CORE::CDataNode pageNode( "page", GUCEF_DATATYPE_OBJECT ), pageParsed;
        ASSERT_TRUE( page.Serialize( pageNode ) && ThroughJson( pageNode, pageParsed ) );
        CAssetLightmapPage pageBack;
        ASSERT_TRUE( pageBack.Deserialize( pageParsed ) );
        ASSERT_TRUE( CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL == pageBack.m_encoding && page.m_file == pageBack.m_file && page.m_directionFile == pageBack.m_directionFile );
        ASSERT_TRUE( page.m_skyOcclusionFile == pageBack.m_skyOcclusionFile && page.m_aoMaskFile == pageBack.m_aoMaskFile && 512 == pageBack.m_width && 256 == pageBack.m_height );
        // a name that is no encoding is refused
        pageParsed.SetAttribute( "encoding", "nonsense" );
        ASSERT_FALSE( pageBack.Deserialize( pageParsed ) );

        for ( UInt32 b=0; b<2; ++b )
        {
            CAssetLightmapBinding binding = b == 0 ? MakeBinding( 4, -1 ) : MakeBinding( -1, 3 );
            CORE::CDataNode bindingNode( "binding", GUCEF_DATATYPE_OBJECT ), bindingParsed;
            ASSERT_TRUE( binding.Serialize( bindingNode ) && ThroughJson( bindingNode, bindingParsed ) );
            CAssetLightmapBinding back;
            ASSERT_TRUE( back.Deserialize( bindingParsed ) && SameBinding( binding, back ) );
            // the biases are an array: the facts carry their number only
            ASSERT_TRUE( back.instanceBiases.empty() && binding.instanceBiases.size() == bindingParsed.GetAttributeValueOrChildValueByName( "instanceBiasCount" ).AsUInt32( 99 ) );
        }

        CAssetReflectionProbe probe = MakeProbe( 6 );
        CORE::CDataNode probeNode( "probe", GUCEF_DATATYPE_OBJECT ), probeParsed;
        ASSERT_TRUE( probe.Serialize( probeNode ) && ThroughJson( probeNode, probeParsed ) );
        CAssetReflectionProbe probeBack;
        ASSERT_TRUE( probeBack.Deserialize( probeParsed ) );
        ASSERT_TRUE( 6 == probeBack.node && CAssetReflectionProbe::SHAPE_BOX == probeBack.shape && 300.0f == probeBack.influenceRadius && 50.0f == probeBack.blendDistance );
        ASSERT_TRUE( 400.0f == probeBack.boxExtents[ 0 ] && 200.0f == probeBack.boxExtents[ 1 ] && 600.0f == probeBack.boxExtents[ 2 ] && 20.0f == probeBack.boxOffset[ 1 ] );
        ASSERT_TRUE( probeBack.boxProjection && -3.0f == probeBack.captureOffset[ 2 ] && 1.5f == probeBack.intensity && 0.4f == probeBack.averageBrightness && 5 == probeBack.priority );
        ASSERT_TRUE( probe.cubeFile == probeBack.cubeFile && CAssetReflectionProbe::MIPS_FILAMENT == probeBack.mips && probeBack.prefiltered );

        CAssetLightProbeField field = MakeTetraField();
        field.boundsMin[ 1 ] = -2.0f; field.boundsMax[ 2 ] = 9.0f;
        field.indirectionDims[ 0 ] = 4; field.indirectionDims[ 1 ] = 5; field.indirectionDims[ 2 ] = 6;
        field.brickSize = 5;
        field.brickDataDims[ 0 ] = 20; field.brickDataDims[ 1 ] = 25; field.brickDataDims[ 2 ] = 30;
        field.gridDims[ 2 ] = 7;
        field.bricksFile = "baked/level.vlm";
        field.sampleRadii.push_back( 1.0f );
        CORE::CDataNode fieldNode( "field", GUCEF_DATATYPE_OBJECT ), fieldParsed;
        ASSERT_TRUE( field.Serialize( fieldNode ) && ThroughJson( fieldNode, fieldParsed ) );
        CAssetLightProbeField fieldBack;
        ASSERT_TRUE( fieldBack.Deserialize( fieldParsed ) );
        ASSERT_TRUE( CAssetLightProbeField::KIND_TETRAHEDRA == fieldBack.kind && CORE::CString( "unity" ) == fieldBack.sourceAxes );
        ASSERT_TRUE( -2.0f == fieldBack.boundsMin[ 1 ] && 9.0f == fieldBack.boundsMax[ 2 ] && 5 == fieldBack.indirectionDims[ 1 ] && 5 == fieldBack.brickSize );
        ASSERT_TRUE( 30 == fieldBack.brickDataDims[ 2 ] && 7 == fieldBack.gridDims[ 2 ] && field.bricksFile == fieldBack.bricksFile );
        ASSERT_TRUE( fieldBack.positions.empty() && fieldBack.sh.empty() && fieldBack.tetrahedra.empty() && fieldBack.tetraMatrices.empty() && fieldBack.hullRays.empty() && fieldBack.sampleRadii.empty() );
        ASSERT_TRUE( 5 == fieldParsed.GetAttributeValueOrChildValueByName( "positionCount" ).AsUInt32( 0 ) && 135 == fieldParsed.GetAttributeValueOrChildValueByName( "shCount" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 2 == fieldParsed.GetAttributeValueOrChildValueByName( "tetrahedronCount" ).AsUInt32( 0 ) && 1 == fieldParsed.GetAttributeValueOrChildValueByName( "hullRayCount" ).AsUInt32( 0 ) );
        fieldParsed.SetAttribute( "kind", "nonsense" );
        ASSERT_FALSE( fieldBack.Deserialize( fieldParsed ) );

        CAssetLight light;
        light.bakeMode = CAssetLight::BAKEMODE_MIXED;
        light.shadowChannel = 2;
        CORE::CDataNode lightNode( "light", GUCEF_DATATYPE_OBJECT ), lightParsed;
        ASSERT_TRUE( light.Serialize( lightNode ) && ThroughJson( lightNode, lightParsed ) );
        CAssetLight lightBack;
        ASSERT_TRUE( lightBack.Deserialize( lightParsed ) && CAssetLight::BAKEMODE_MIXED == lightBack.bakeMode && 2 == lightBack.shadowChannel );
        light.bakeMode = CAssetLight::BAKEMODE_BAKED;
        light.shadowChannel = -1;
        CORE::CDataNode bakedNode( "light", GUCEF_DATATYPE_OBJECT ), bakedParsed;
        ASSERT_TRUE( light.Serialize( bakedNode ) && ThroughJson( bakedNode, bakedParsed ) && lightBack.Deserialize( bakedParsed ) );
        ASSERT_TRUE( CAssetLight::BAKEMODE_BAKED == lightBack.bakeMode && -1 == lightBack.shadowChannel );
        // a light without baking facts writes none
        CAssetLight plainLight;
        CORE::CDataNode plainNode( "light", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plainLight.Serialize( plainNode ) && !plainNode.IsAttribute( "bakeMode" ) && !plainNode.IsAttribute( "shadowChannel" ) );

        CAssetEnvironment environment;
        environment.hasAmbientSH = true;
        for ( UInt32 i=0; i<27; ++i )
            environment.ambientSH[ i ] = 0.25f * (Float32) i - 3.0f;
        ASSERT_FALSE( environment.IsEmpty() );
        CORE::CDataNode environmentNode( "environment", GUCEF_DATATYPE_OBJECT ), environmentParsed;
        ASSERT_TRUE( environment.Serialize( environmentNode ) && ThroughJson( environmentNode, environmentParsed ) );
        CAssetEnvironment environmentBack;
        ASSERT_TRUE( environmentBack.Deserialize( environmentParsed ) && environmentBack.hasAmbientSH );
        for ( UInt32 i=0; i<27; ++i )
            ASSERT_TRUE( environment.ambientSH[ i ] == environmentBack.ambientSH[ i ] );
        CAssetEnvironment plainEnvironment;
        plainEnvironment.hasAmbient = true;
        CORE::CDataNode plainEnvironmentNode( "environment", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plainEnvironment.Serialize( plainEnvironmentNode ) && GUCEF_NULL == plainEnvironmentNode.FindChild( "ambientSH" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the whole model writes and reads back with one entry per written entry and without arrays, and refuses entries it cannot read" )
    try
    {
        const CAssetBakedLighting baked = MakeBakedLighting();
        ASSERT_FALSE( baked.IsEmpty() );
        CORE::CDataNode node( "bakedLighting", GUCEF_DATATYPE_OBJECT ), parsed;
        ASSERT_TRUE( baked.Serialize( node ) && ThroughJson( node, parsed ) );
        CAssetBakedLighting back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == back.source && 0.75f == back.reflectionIntensity && 2 == back.pages.size() && 2 == back.bindings.size() );
        ASSERT_TRUE( 1 == back.reflectionProbes.size() && 1 == back.probeFields.size() && back.notConverted.GetAttributeValueOrChildValueByName( "enlighten" ).AsBool( false ) );
        ASSERT_TRUE( SameBinding( baked.bindings[ 1 ], back.bindings[ 1 ] ) && back.bindings[ 1 ].instanceBiases.empty() && back.probeFields[ 0 ].positions.empty() );

        // only the intensity differs from a new model: not empty
        CAssetBakedLighting onlyIntensity;
        onlyIntensity.reflectionIntensity = 2.0f;
        ASSERT_FALSE( onlyIntensity.IsEmpty() );

        // a page with an unknown encoding is refused, the other entries are still read
        CORE::CDataNode* pages = parsed.FindChild( "pages" );
        ASSERT_TRUE( GUCEF_NULL != pages && GUCEF_NULL != pages->GetFirstChild() );
        const_cast< CORE::CDataNode* >( pages->GetFirstChild() )->SetAttribute( "encoding", "nonsense" );
        ASSERT_FALSE( back.Deserialize( parsed ) );
        ASSERT_TRUE( 2 == back.pages.size() && 2 == back.bindings.size() && 1 == back.probeFields.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the validity rules name the inconsistency" )
    try
    {
        CORE::CString problem;
        CAssetBakedLighting baked = MakeBakedLighting();
        baked.probeFields.push_back( MakeGridField() );
        ASSERT_TRUE( baked.IsValid( problem, 4 ) );

        CAssetBakedLighting wrong = baked;
        wrong.bindings[ 0 ].page = 2;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.bindings[ 0 ].shadowPage = 5;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.bindings[ 0 ].node = -1;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.bindings[ 1 ].node = 0;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.bindings[ 1 ].instanceBiases.push_back( 1.0f );
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        ASSERT_FALSE( wrong.IsValid( problem, 2 ) );
        wrong = baked;
        wrong.reflectionProbes[ 0 ].node = -1;
        ASSERT_FALSE( wrong.IsValid( problem, 4 ) );

        // the probe fields
        wrong = baked;
        wrong.probeFields[ 0 ].sh.pop_back();
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.probeFields[ 0 ].tetrahedra[ 2 ] = 5;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.probeFields[ 0 ].tetrahedra[ 5 ] = 2;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.probeFields[ 0 ].tetraMatrices.pop_back();
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.probeFields[ 1 ].gridDims[ 2 ] = 4;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong = baked;
        wrong.probeFields[ 1 ].kind = CAssetLightProbeField::KIND_SAMPLES;
        ASSERT_FALSE( wrong.IsValid( problem ) );
        wrong.probeFields[ 1 ].sampleRadii.assign( 6, 1.0f );
        ASSERT_TRUE( wrong.IsValid( problem ) );
        wrong.probeFields[ 1 ].kind = CAssetLightProbeField::KIND_BRICKS;
        ASSERT_FALSE( wrong.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: scaling the distances scales radius, box, offsets, positions and bounds and leaves the coefficients" )
    try
    {
        CAssetBakedLighting baked = MakeBakedLighting();
        baked.probeFields.push_back( MakeGridField() );
        const CAssetBakedLighting before = baked;
        baked.ScaleDistances( 0.01f );

        const CAssetReflectionProbe& probe = baked.reflectionProbes[ 0 ];
        ASSERT_TRUE( Near( 3.0f, probe.influenceRadius ) && Near( 4.0f, probe.boxExtents[ 0 ] ) && Near( 6.0f, probe.boxExtents[ 2 ] ) && Near( 0.2f, probe.boxOffset[ 1 ] ) );
        ASSERT_TRUE( Near( 0.5f, probe.blendDistance ) && Near( 0.02f, probe.captureOffset[ 1 ] ) && 1.5f == probe.intensity && 0.4f == probe.averageBrightness );

        const CAssetLightProbeField& tetra = baked.probeFields[ 0 ];
        ASSERT_TRUE( Near( 1.0f, tetra.positions[ 3 ] ) && Near( 2.0f, tetra.positions[ 7 ] ) && Near( 3.0f, tetra.positions[ 11 ] ) && Near( 2.0f, tetra.hullRays[ 2 ] ) );
        for ( size_t i=0; i<tetra.sh.size(); ++i )
            ASSERT_TRUE( tetra.sh[ i ] == before.probeFields[ 0 ].sh[ i ] );
        // the matrix maps a scaled position to the same barycentric coordinates: x' = 0.01 x, so M3' = M3 / 0.01 and the translation stays
        ASSERT_TRUE( Near( 1.0f, tetra.tetraMatrices[ 0 ], 1e-3f ) && Near( 0.5f, tetra.tetraMatrices[ 5 ], 1e-3f ) && Near( 100.0f / 300.0f, tetra.tetraMatrices[ 10 ], 1e-3f ) );
        ASSERT_TRUE( Near( 1.0f, tetra.tetraMatrices[ 12 + 3 ] ) && Near( -1.0f, tetra.tetraMatrices[ 12 + 7 ] ) );

        const CAssetLightProbeField& grid = baked.probeFields[ 1 ];
        ASSERT_TRUE( Near( 1.0f, grid.boundsMax[ 0 ] ) && Near( 0.1f, grid.boundsMin[ 1 ] ) && Near( -1.0f, grid.boundsMin[ 2 ] ) && Near( 2.0f, grid.boundsMax[ 2 ] ) );
        ASSERT_TRUE( 2 == grid.gridDims[ 0 ] && 3 == grid.gridDims[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the normaliser converts the probes to the axes and units of glTF, keeps the coefficients and the uv scale and bias, and barycentric coordinates stay what they were" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeRotatedSystem();
        for ( UInt32 n=0; n<4; ++n )
            scene.AddNode( "N" + CORE::UInt32ToString( n ) );
        scene.m_bakedLighting = MakeBakedLighting();
        scene.m_bakedLighting.probeFields.push_back( MakeGridField() );
        const CAssetBakedLighting before = scene.m_bakedLighting;

        // the barycentric coordinates of a point inside cell 1 with the matrix as written
        const CAssetLightProbeField& source = before.probeFields[ 0 ];
        const Float32 x[ 3 ] = { 40.0f, 50.0f, 60.0f };
        Float32 bary[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            bary[ r ] = source.tetraMatrices[ 12 + r * 4 + 0 ] * x[ 0 ] + source.tetraMatrices[ 12 + r * 4 + 1 ] * x[ 1 ] + source.tetraMatrices[ 12 + r * 4 + 2 ] * x[ 2 ] + source.tetraMatrices[ 12 + r * 4 + 3 ];

        CConversionReport report;
        report.SelectAsset( "lighting.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );

        // (x, y, z) cm is (x, z, -y) / 100 m
        const CAssetLightProbeField& tetra = scene.m_bakedLighting.probeFields[ 0 ];
        ASSERT_TRUE( Near( 1.0f, tetra.positions[ 3 ] ) && Near( 0.0f, tetra.positions[ 4 ] ) && Near( 0.0f, tetra.positions[ 5 ] ) );
        ASSERT_TRUE( Near( 0.0f, tetra.positions[ 6 ] ) && Near( 0.0f, tetra.positions[ 7 ] ) && Near( -2.0f, tetra.positions[ 8 ] ) );
        ASSERT_TRUE( Near( 0.0f, tetra.positions[ 9 ] ) && Near( 3.0f, tetra.positions[ 10 ] ) && Near( 0.0f, tetra.positions[ 11 ] ) );
        ASSERT_TRUE( Near( 0.0f, tetra.hullRays[ 0 ] ) && Near( 2.0f, tetra.hullRays[ 1 ] ) && Near( -1.0f, tetra.hullRays[ 2 ] ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == tetra.sourceAxes );
        for ( size_t i=0; i<tetra.sh.size(); ++i )
            ASSERT_TRUE( tetra.sh[ i ] == source.sh[ i ] );

        const Float32 q[ 3 ] = { x[ 0 ] * 0.01f, x[ 2 ] * 0.01f, -x[ 1 ] * 0.01f };
        for ( UInt32 r=0; r<3; ++r )
        {
            const Float32 converted = tetra.tetraMatrices[ 12 + r * 4 + 0 ] * q[ 0 ] + tetra.tetraMatrices[ 12 + r * 4 + 1 ] * q[ 1 ] + tetra.tetraMatrices[ 12 + r * 4 + 2 ] * q[ 2 ] + tetra.tetraMatrices[ 12 + r * 4 + 3 ];
            ASSERT_TRUE( Near( bary[ r ], converted, 1e-3f ) );
        }

        // the probe: the offset moves with the axes, the sizes are sizes along the converted axes
        const CAssetReflectionProbe& probe = scene.m_bakedLighting.reflectionProbes[ 0 ];
        ASSERT_TRUE( Near( 0.1f, probe.boxOffset[ 0 ] ) && Near( 0.3f, probe.boxOffset[ 1 ] ) && Near( -0.2f, probe.boxOffset[ 2 ] ) );
        ASSERT_TRUE( Near( 4.0f, probe.boxExtents[ 0 ] ) && Near( 6.0f, probe.boxExtents[ 1 ] ) && Near( 2.0f, probe.boxExtents[ 2 ] ) && Near( 3.0f, probe.influenceRadius ) );
        ASSERT_TRUE( Near( -0.01f, probe.captureOffset[ 0 ] ) && Near( -0.03f, probe.captureOffset[ 1 ] ) && Near( -0.02f, probe.captureOffset[ 2 ] ) );

        // the grid: the bounds follow the axes and are ordered again, the dimensions follow the bounds
        const CAssetLightProbeField& grid = scene.m_bakedLighting.probeFields[ 1 ];
        ASSERT_TRUE( Near( 0.0f, grid.boundsMin[ 0 ] ) && Near( 1.0f, grid.boundsMax[ 0 ] ) && Near( -1.0f, grid.boundsMin[ 1 ] ) && Near( 2.0f, grid.boundsMax[ 1 ] ) );
        ASSERT_TRUE( Near( -0.2f, grid.boundsMin[ 2 ] ) && Near( -0.1f, grid.boundsMax[ 2 ] ) );
        ASSERT_TRUE( 2 == grid.gridDims[ 0 ] && 3 == grid.gridDims[ 1 ] && 1 == grid.gridDims[ 2 ] );

        // the bindings are not lengths
        ASSERT_TRUE( SameBinding( before.bindings[ 0 ], scene.m_bakedLighting.bindings[ 0 ] ) && SameBinding( before.bindings[ 1 ], scene.m_bakedLighting.bindings[ 1 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: removing nodes drops the bindings and probes of removed nodes and instance batches and follows the indices" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 a = scene.AddNode( "A", (Int32) root );
        const UInt32 b = scene.AddNode( "B", (Int32) root );
        const UInt32 c = scene.AddNode( "C", (Int32) root );
        const UInt32 d = scene.AddNode( "D", (Int32) root );
        scene.m_meshes.push_back( CAssetMesh() );
        for ( UInt32 i=0; i<3; ++i )
        {
            CAssetInstanceBatch batch;
            batch.node = i == 0 ? b : ( i == 1 ? c : d );
            batch.mesh = 0;
            scene.m_instanceBatches.push_back( batch );
        }
        scene.m_bakedLighting.source = "unreal";
        scene.m_bakedLighting.pages.push_back( MakePage() );
        scene.m_bakedLighting.pages.push_back( MakePage() );
        scene.m_bakedLighting.bindings.push_back( MakeBinding( (Int32) a, -1 ) );
        scene.m_bakedLighting.bindings.push_back( MakeBinding( (Int32) c, -1 ) );
        scene.m_bakedLighting.bindings.push_back( MakeBinding( -1, 0 ) );
        scene.m_bakedLighting.bindings.push_back( MakeBinding( -1, 2 ) );
        scene.m_bakedLighting.reflectionProbes.push_back( MakeProbe( (Int32) a ) );
        scene.m_bakedLighting.reflectionProbes.push_back( MakeProbe( (Int32) d ) );

        // A and B go: the binding of A, the batch of B and the binding of that batch go, the others follow
        CAssetScene::TUInt32Set remove;
        remove.insert( a );
        remove.insert( b );
        ASSERT_TRUE( 2 == scene.RemoveNodes( remove ) );
        ASSERT_TRUE( 2 == scene.m_instanceBatches.size() );
        ASSERT_TRUE( 2 == scene.m_bakedLighting.bindings.size() );
        ASSERT_TRUE( scene.m_bakedLighting.bindings[ 0 ].node == scene.FindNode( "C" ) && -1 == scene.m_bakedLighting.bindings[ 0 ].instanceBatch );
        ASSERT_TRUE( -1 == scene.m_bakedLighting.bindings[ 1 ].node && 1 == scene.m_bakedLighting.bindings[ 1 ].instanceBatch && scene.m_instanceBatches[ 1 ].node == (UInt32) scene.FindNode( "D" ) );
        ASSERT_TRUE( 1 == scene.m_bakedLighting.reflectionProbes.size() && scene.m_bakedLighting.reflectionProbes[ 0 ].node == scene.FindNode( "D" ) );
        CORE::CString problem;
        ASSERT_TRUE( scene.m_bakedLighting.IsValid( problem, (UInt32) scene.m_nodes.size() ) );
        ASSERT_TRUE( scene.IsBakedLightingNode( (UInt32) scene.FindNode( "C" ) ) && scene.IsBakedLightingNode( (UInt32) scene.FindNode( "D" ) ) && !scene.IsBakedLightingNode( (UInt32) scene.FindNode( "Root" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: pruning keeps the empty nodes that a binding or a probe names and a clone of a subtree has no bindings" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        scene.AddNode( "Unused", (Int32) root );
        const UInt32 bound = scene.AddNode( "Bound", (Int32) root );
        const UInt32 probeNode = scene.AddNode( "Probe", (Int32) root );
        scene.m_bakedLighting.source = "unity";
        scene.m_bakedLighting.pages.push_back( MakePage() );
        scene.m_bakedLighting.bindings.push_back( MakeBinding( (Int32) bound, -1 ) );
        scene.m_bakedLighting.reflectionProbes.push_back( MakeProbe( (Int32) probeNode ) );

        UInt32 copy = 0;
        ASSERT_TRUE( scene.CloneSubtree( bound, (Int32) root, copy ) );
        ASSERT_TRUE( 1 == scene.m_bakedLighting.bindings.size() && !scene.IsBakedLightingNode( copy ) );

        CPruneEmptyNodesPostProcessor prune;
        CConversionReport report;
        report.SelectAsset( "lighting.stub" );
        ASSERT_TRUE( prune.Process( scene, CORE::CDataNode(), report ) );
        ASSERT_TRUE( scene.FindNode( "Unused" ) < 0 && scene.FindNode( "Bound" ) >= 0 && scene.FindNode( "Probe" ) >= 0 );
        ASSERT_TRUE( scene.m_bakedLighting.bindings[ 0 ].node == scene.FindNode( "Bound" ) && scene.m_bakedLighting.reflectionProbes[ 0 ].node == scene.FindNode( "Probe" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the summary counts pages, bindings, probe fields, probes and reflection probes and writes them only when present" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        CAssetSceneSummary none;
        none.Compute( scene );
        CORE::CDataNode noneNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( none.Serialize( noneNode ) );
        ASSERT_FALSE( noneNode.IsAttribute( "lightmapPages" ) || noneNode.IsAttribute( "lightmapBindings" ) || noneNode.IsAttribute( "lightProbeFields" ) ||
                      noneNode.IsAttribute( "lightProbes" ) || noneNode.IsAttribute( "reflectionProbes" ) );

        scene.m_bakedLighting = MakeBakedLighting();
        scene.m_bakedLighting.probeFields.push_back( MakeGridField() );
        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 2 == summary.lightmapPageCount && 2 == summary.lightmapBindingCount && 2 == summary.lightProbeFieldCount && 11 == summary.lightProbeCount && 1 == summary.reflectionProbeCount );
        CORE::CDataNode node( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( summary.Serialize( node ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "lightmapPages" ).AsUInt32( 0 ) && 2 == node.GetAttributeValueOrChildValueByName( "lightmapBindings" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "lightProbeFields" ).AsUInt32( 0 ) && 11 == node.GetAttributeValueOrChildValueByName( "lightProbes" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 1 == node.GetAttributeValueOrChildValueByName( "reflectionProbes" ).AsUInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the sidecar writes the block only when the scene has baked lighting and reads it back with one entry per written entry" )
    try
    {
        CConversionReportEntry entry;
        CAssetPackContext context;
        CAssetScene scene;
        scene.AddNode( "Root" );
        CORE::CDataNode plain;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plain );
        ASSERT_TRUE( GUCEF_NULL == plain.FindChild( "bakedLighting" ) );
        const CORE::CString plainJson = CCanonicalJson::ToJson( plain );

        scene.m_bakedLighting = MakeBakedLighting();
        CORE::CDataNode with;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", with );
        ASSERT_TRUE( GUCEF_NULL != with.FindChild( "bakedLighting" ) );

        scene.m_bakedLighting = CAssetBakedLighting();
        CORE::CDataNode cleared;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", cleared );
        ASSERT_TRUE( plainJson == CCanonicalJson::ToJson( cleared ) );

        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( with, parsed ) );
        CAssetBakedLighting back;
        ASSERT_TRUE( CConversionSidecar::ReadBakedLighting( parsed, back ) );
        ASSERT_TRUE( 2 == back.pages.size() && 2 == back.bindings.size() && 1 == back.reflectionProbes.size() && 1 == back.probeFields.size() && 0.75f == back.reflectionIntensity );
        ASSERT_TRUE( SameBinding( MakeBinding( 1, -1 ), back.bindings[ 0 ] ) );

        CORE::CDataNode plainParsed;
        ASSERT_TRUE( ThroughJson( plain, plainParsed ) );
        back = MakeBakedLighting();
        ASSERT_TRUE( CConversionSidecar::ReadBakedLighting( plainParsed, back ) && back.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
