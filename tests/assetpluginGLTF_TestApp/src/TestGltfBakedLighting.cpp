/*
 *  assetpluginGLTF_TestApp: Tests of the baked lighting in the glTF files of the asset converter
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfBakedLighting.h"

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

bool
GetPlugins( TAssetImporterPtr& importer, TAssetExporterPtr& exporter )
{
    CAssetPluginRegistry& registry = CAssetConverterGlobal::Instance()->GetPluginRegistry();
    return registry.TryGetImporter( "gltf", importer ) && registry.TryGetExporter( "gltf", exporter );
}

bool
Export( const CAssetScene& source, const CORE::CString& folder, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    return GetPlugins( importer, exporter ) && exporter->Export( source, folder, report );
}

bool
Import( const CORE::CString& folder, const CORE::CString& file, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    CAssetPackContext context;
    return GetPlugins( importer, exporter ) && OpenPackContext( context, folder, folder + "/inter" ) && importer->Import( folder + "/" + file, context, result, report );
}

/** Exports the scene into the folder and reads it back; false when a step fails */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    if ( !Export( source, folder, report ) )
        return false;
    result.name = source.name;
    return Import( folder, source.name + ".gltf", result, report );
}

/** Whether the floats are the same bits, so also the same sign of zero */
bool
SameFloats( const GUCEF::vector< Float32 >& a, const GUCEF::vector< Float32 >& b )
{
    return a.size() == b.size() && ( a.empty() || 0 == memcmp( &a[ 0 ], &b[ 0 ], a.size() * sizeof( Float32 ) ) );
}

template< typename T >
bool
SameInts( const GUCEF::vector< T >& a, const GUCEF::vector< T >& b )
{
    return a == b;
}

void
Add3( GUCEF::vector< Float32 >& list, Float32 a, Float32 b, Float32 c )
{
    list.push_back( a ); list.push_back( b ); list.push_back( c );
}

/** The first binding on a node and one on an instance batch, with awkward float values, and a tetrahedra field with missing neighbours and a grid field */
void
BuildBakedScene( CAssetScene& scene, const CORE::CString& name )
{
    BuildTriangleScene( scene, name );
    scene.meshes[ 0 ].lightmapUvSet = 1;
    scene.meshes[ 0 ].lightmapResolution = 128;
    scene.meshes[ 0 ].lightmapUvGenerated = true;

    CAssetBakedLighting& baked = scene.bakedLighting;
    baked.source = "unity";
    baked.pages.push_back( CAssetLightmapPage() );
    baked.pages[ 0 ].file = "baked/page0.dds";
    baked.pages[ 0 ].width = 64;
    baked.pages[ 0 ].height = 64;

    CAssetLightmapBinding onNode;
    onNode.node = 0;
    onNode.page = 0;
    onNode.scaleBias[ 2 ] = 0.1f;
    baked.bindings.push_back( onNode );
    CAssetLightmapBinding onBatch;
    onBatch.instanceBatch = 0;
    onBatch.page = 0;
    onBatch.instanceBiases.push_back( 0.0f ); onBatch.instanceBiases.push_back( -0.0f ); onBatch.instanceBiases.push_back( 1e-30f ); onBatch.instanceBiases.push_back( 0.3333333f );
    onBatch.instanceBiases.push_back( 0.5f ); onBatch.instanceBiases.push_back( 0.25f ); onBatch.instanceBiases.push_back( 0.125f ); onBatch.instanceBiases.push_back( -7.0f );
    baked.bindings.push_back( onBatch );

    CAssetLightProbeField tetra;
    tetra.kind = CAssetLightProbeField::KIND_TETRAHEDRA;
    tetra.sourceAxes = "unity";
    for ( UInt32 p=0; p<4; ++p )
    {
        Add3( tetra.positions, (Float32) p, 2.0f * (Float32) p + 0.1f, -3.3333333f * (Float32) p );
        for ( UInt32 c=0; c<27; ++c )
            tetra.sh.push_back( 0.01f * (Float32) ( p * 27 + c ) - 0.5f );
    }
    const Int32 cells[ 8 ] = { 0, 1, 2, 3, -1, -1, -1, -1 };
    for ( UInt32 i=0; i<8; ++i )
        tetra.tetrahedra.push_back( cells[ i ] );
    for ( UInt32 i=0; i<12; ++i )
        tetra.tetraMatrices.push_back( 0.125f * (Float32) i );
    Add3( tetra.hullRays, 1.0f, 0.0f, -1.0f );
    baked.probeFields.push_back( tetra );

    CAssetLightProbeField samples;
    samples.kind = CAssetLightProbeField::KIND_SAMPLES;
    samples.sourceAxes = "unreal";
    Add3( samples.positions, 5.0f, 6.0f, 7.0f );
    for ( UInt32 c=0; c<27; ++c )
        samples.sh.push_back( 1.0f );
    samples.sampleRadii.push_back( 12.5f );
    baked.probeFields.push_back( samples );

    // a field of bricks keeps its data in a file: no arrays
    CAssetLightProbeField bricks;
    bricks.kind = CAssetLightProbeField::KIND_BRICKS;
    bricks.bricksFile = "baked/level.vlm";
    baked.probeFields.push_back( bricks );

    CAssetReflectionProbe probe;
    probe.node = 0;
    probe.cubeFile = "baked/probe0.dds";
    baked.reflectionProbes.push_back( probe );

    CAssetInstanceBatch batch;
    batch.node = 0;
    batch.mesh = 0;
    scene.instanceBatches.push_back( batch );
}

bool
SameArrays( const CAssetLightProbeField& a, const CAssetLightProbeField& b )
{
    return SameFloats( a.positions, b.positions ) && SameFloats( a.sh, b.sh ) && SameInts( a.tetrahedra, b.tetrahedra ) &&
           SameFloats( a.tetraMatrices, b.tetraMatrices ) && SameFloats( a.hullRays, b.hullRays ) && SameFloats( a.sampleRadii, b.sampleRadii );
}

/** Reads a written glTF file back as a data tree */
bool
LoadJson( const CORE::CString& vfsPath, CORE::CDataNode& tree )
{
    return CCanonicalJson::Parse( ReadVfsText( vfsPath ), tree );
}

/** The element 'index' of the array member 'name' of 'node' */
CORE::CDataNode*
GetElementOf( CORE::CDataNode* node, const char* name, UInt32 index )
{
    CORE::CDataNode* array = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( name );
    if ( GUCEF_NULL == array )
        return GUCEF_NULL;
    CORE::CDataNode* element = array->GetFirstChild();
    for ( UInt32 i=0; i<index && GUCEF_NULL != element; ++i )
        element = element->GetNext();
    return element;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfBakedLightingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the arrays of the bindings and the probe fields come back bit for bit, the mesh and node facts are written and the file validates" )
    try
    {
        MakeWorkFolder( "bake" );
        CAssetScene source;
        BuildBakedScene( source, "baked" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/bake/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "bake/out/baked.gltf" ), problem ) );

        // the arrays by position; the node and instance batch of the binding come with them
        ASSERT_TRUE( 2 == result.bakedLighting.bindings.size() && 3 == result.bakedLighting.probeFields.size() );
        ASSERT_TRUE( 0 == result.bakedLighting.bindings[ 0 ].node && -1 == result.bakedLighting.bindings[ 0 ].instanceBatch && result.bakedLighting.bindings[ 0 ].instanceBiases.empty() );
        ASSERT_TRUE( -1 == result.bakedLighting.bindings[ 1 ].node && 0 == result.bakedLighting.bindings[ 1 ].instanceBatch );
        ASSERT_TRUE( SameFloats( source.bakedLighting.bindings[ 1 ].instanceBiases, result.bakedLighting.bindings[ 1 ].instanceBiases ) );
        ASSERT_TRUE( SameArrays( source.bakedLighting.probeFields[ 0 ], result.bakedLighting.probeFields[ 0 ] ) );
        ASSERT_TRUE( SameArrays( source.bakedLighting.probeFields[ 1 ], result.bakedLighting.probeFields[ 1 ] ) );
        ASSERT_TRUE( SameArrays( source.bakedLighting.probeFields[ 2 ], result.bakedLighting.probeFields[ 2 ] ) );
        ASSERT_TRUE( -1 == result.bakedLighting.probeFields[ 0 ].tetrahedra[ 4 ] && 3 == result.bakedLighting.probeFields[ 0 ].tetrahedra[ 3 ] );

        // the facts of the mesh and the extras of the node
        ASSERT_TRUE( 1 == result.meshes[ 0 ].lightmapUvSet && 128 == result.meshes[ 0 ].lightmapResolution && result.meshes[ 0 ].lightmapUvGenerated );
        ASSERT_FALSE( result.nodes[ 0 ].extras.IsAttribute( "gucefLightmapBinding" ) );
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( "work/bake/out/baked.gltf", tree ) );
        const CORE::CDataNode* nodeExtras = GetElementOf( &tree, "nodes", 0 )->FindChild( "extras" );
        ASSERT_TRUE( GUCEF_NULL != nodeExtras && 0 == nodeExtras->GetAttributeValueOrChildValueByName( "gucefLightmapBinding" ).AsInt32( -1 ) );
        const CORE::CDataNode* extensionsUsed = tree.FindChild( "extensionsUsed" );
        CORE::CString::StringSet declared;
        for ( const CORE::CDataNode* i = GUCEF_NULL == extensionsUsed ? GUCEF_NULL : extensionsUsed->GetFirstChild(); GUCEF_NULL != i; i = i->GetNext() )
            declared.insert( i->GetValue().AsString() );
        ASSERT_TRUE( declared.end() != declared.find( "GUCEF_baked_lighting" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the facts of the sidecar and the arrays of the glTF merge by position into valid baked lighting" )
    try
    {
        MakeWorkFolder( "bakemerge" );
        CAssetScene source;
        BuildBakedScene( source, "merge" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/bakemerge/out", result, report ) );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( source, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        CAssetBakedLighting merged;
        ASSERT_TRUE( CConversionSidecar::ReadBakedLighting( parsed, merged ) );
        ASSERT_TRUE( merged.bindings.size() == result.bakedLighting.bindings.size() && merged.probeFields.size() == result.bakedLighting.probeFields.size() );
        for ( size_t b=0; b<merged.bindings.size(); ++b )
            merged.bindings[ b ].instanceBiases = result.bakedLighting.bindings[ b ].instanceBiases;
        for ( size_t f=0; f<merged.probeFields.size(); ++f )
        {
            const CAssetLightProbeField& read = result.bakedLighting.probeFields[ f ];
            merged.probeFields[ f ].positions = read.positions; merged.probeFields[ f ].sh = read.sh; merged.probeFields[ f ].tetrahedra = read.tetrahedra;
            merged.probeFields[ f ].tetraMatrices = read.tetraMatrices; merged.probeFields[ f ].hullRays = read.hullRays; merged.probeFields[ f ].sampleRadii = read.sampleRadii;
        }
        CORE::CString problem;
        const bool isValid = merged.IsValid( problem, (UInt32) result.nodes.size() );
        if ( !isValid )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestGltfBakedLighting: the merged baked lighting is not valid: " << problem );
        ASSERT_TRUE( isValid );
        ASSERT_TRUE( SameArrays( source.bakedLighting.probeFields[ 0 ], merged.probeFields[ 0 ] ) && SameFloats( source.bakedLighting.bindings[ 1 ].instanceBiases, merged.bindings[ 1 ].instanceBiases ) );
        ASSERT_TRUE( 1 == merged.reflectionProbes.size() && 1 == merged.pages.size() && CORE::CString( "unity" ) == merged.source );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: a scene without it writes no extension, no node or mesh extras for it, is the same bytes twice, and the exporter version covers the carriage" )
    try
    {
        MakeWorkFolder( "bakeplain" );
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( plain, "work/bakeplain/out", result, report ) );
        const CORE::CString text = ReadVfsText( "work/bakeplain/out/plain.gltf" );
        ASSERT_TRUE( text.HasSubstr( "GUCEF_baked_lighting" ) < 0 && text.HasSubstr( "gucefLightmap" ) < 0 );
        ASSERT_TRUE( result.bakedLighting.IsEmpty() && -1 == result.meshes[ 0 ].lightmapUvSet && !result.meshes[ 0 ].HasLightmapFacts() );

        MakeWorkFolder( "bakedet" );
        CAssetScene source;
        BuildBakedScene( source, "det" );
        CConversionReport reportA, reportB;
        ASSERT_TRUE( Export( source, "work/bakedet/a", reportA ) && Export( source, "work/bakedet/b", reportB ) );
        ASSERT_TRUE( SameBytes( "work/bakedet/a/det.gltf", "work/bakedet/b/det.gltf" ) && SameBytes( "work/bakedet/a/det.bin", "work/bakedet/b/det.bin" ) );

        // the exporter version is above the one of the first output without the arrays of cloths, grooms, rig logics and baked lighting
        TAssetImporterPtr importer;
        TAssetExporterPtr exporter;
        ASSERT_TRUE( GetPlugins( importer, exporter ) && exporter->GetVersion() >= 4 && importer->GetVersion() >= 5 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: an entry with an array that cannot be read is skipped with a report entry and the other entries are read" )
    try
    {
        MakeWorkFolder( "bakebad" );
        CAssetScene source;
        BuildBakedScene( source, "bad" );
        CConversionReport exportReport;
        ASSERT_TRUE( Export( source, "work/bakebad/out", exportReport ) );
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( "work/bakebad/out/bad.gltf", tree ) );
        CORE::CDataNode* extensions = tree.FindChild( "extensions" );
        ASSERT_TRUE( GUCEF_NULL != extensions );
        CORE::CDataNode* baked = extensions->FindChild( "GUCEF_baked_lighting" );
        ASSERT_TRUE( GUCEF_NULL != baked );
        // the positions of field 0 refer to an accessor that is not there
        CORE::CDataNode* field0 = GetElementOf( baked, "probeFields", 0 );
        ASSERT_TRUE( GUCEF_NULL != field0 );
        field0->SetAttribute( "positions", (UInt32) 99999 );
        ASSERT_TRUE( WriteWorkText( "bakebad/out/bad.gltf", CCanonicalJson::ToJson( tree ) ) );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( Import( "work/bakebad/out", "bad.gltf", result, report ) );
        ASSERT_TRUE( 3 == result.bakedLighting.probeFields.size() );
        ASSERT_TRUE( result.bakedLighting.probeFields[ 0 ].positions.empty() && result.bakedLighting.probeFields[ 0 ].sh.empty() );
        ASSERT_TRUE( SameArrays( source.bakedLighting.probeFields[ 1 ], result.bakedLighting.probeFields[ 1 ] ) );
        ASSERT_TRUE( 1 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
