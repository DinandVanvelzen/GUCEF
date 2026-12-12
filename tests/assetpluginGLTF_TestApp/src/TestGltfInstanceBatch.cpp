/*
 *  assetpluginGLTF_TestApp: Tests of the instance batches in the glTF files of the asset converter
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

#include "TestGltfSupport.h"
#include "TestGltfScenes.h"
#include "TestGltfInstanceBatch.h"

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

/** Exports the scene into the folder and reads it back; false when a step fails or the report holds errors */
bool
RoundTrip( const CAssetScene& source, const CORE::CString& folder, CAssetScene& result, CConversionReport& report )
{
    TAssetImporterPtr importer;
    TAssetExporterPtr exporter;
    if ( !GetPlugins( importer, exporter ) )
        return false;
    if ( !exporter->Export( source, folder, report ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, folder, folder + "/inter" ) )
        return false;
    result.name = source.name;
    return importer->Import( folder + "/" + source.name + ".gltf", context, result, report );
}

void
AddInstance( CAssetInstanceBatch& batch, Float32 tx, Float32 ty, Float32 tz, Float32 rx, Float32 ry, Float32 rz, Float32 rw, Float32 sx, Float32 sy, Float32 sz )
{
    const Float32 t[ 3 ] = { tx, ty, tz }, r[ 4 ] = { rx, ry, rz, rw }, s[ 3 ] = { sx, sy, sz };
    batch.AddInstance( t, r, s );
}

/** A scene with one batch of three instances on the node "Bushes", a foliage type and a grass type */
void
BuildBatchScene( CAssetScene& scene, const CORE::CString& name )
{
    BuildTriangleScene( scene, name );
    const UInt32 node = scene.AddNode( "Bushes" );
    CAssetFoliageType type;
    type.name = "Bush";
    type.mesh = "assets/Bush";
    type.density = 0.5f;
    scene.foliageTypes.push_back( type );
    CAssetGrassType grass;
    grass.name = "Meadow";
    grass.varieties.push_back( type );
    scene.grassTypes.push_back( grass );

    CAssetInstanceBatch batch;
    batch.name = "Bushes";
    batch.node = node;
    batch.source = "assets/Bush";
    batch.foliageType = 0;
    batch.cullEnd = 300.0f;
    batch.castShadows = false;
    AddInstance( batch, 0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 1.0f );
    AddInstance( batch, 1.5f, 0.0f, -2.0f,   0.0f, 0.7071068f, 0.0f, 0.7071068f,   2.0f, 2.0f, 2.0f );
    AddInstance( batch, 10.0f, 20.0f, 30.0f,   0.0f, 0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 0.5f );
    scene.instanceBatches.push_back( batch );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGltfInstanceBatchTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceBatch: three instances survive the export and the import, the metadata comes back from the sidecar" )
    try
    {
        MakeWorkFolder( "batch" );
        CAssetScene source;
        BuildBatchScene( source, "bushes" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/batch/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "batch/out/bushes.gltf" ), problem ) );

        ASSERT_TRUE( 1 == result.instanceBatches.size() );
        const CAssetInstanceBatch& read = result.instanceBatches[ 0 ];
        ASSERT_TRUE( (Int32) read.node == result.FindNode( "Bushes" ) && 3 == read.GetInstanceCount() );
        ASSERT_TRUE( source.instanceBatches[ 0 ].transforms.size() == read.transforms.size() );
        for ( size_t i=0; i<read.transforms.size(); ++i )
            ASSERT_TRUE( Near( source.instanceBatches[ 0 ].transforms[ i ], read.transforms[ i ], 1e-6f ) );
        Float32 min[ 3 ], max[ 3 ];
        ASSERT_TRUE( read.GetPositionBounds( min, max ) && Near( 0.0f, min[ 0 ] ) && Near( 10.0f, max[ 0 ] ) && Near( -2.0f, min[ 2 ] ) && Near( 30.0f, max[ 2 ] ) );

        // the metadata is the sidecar's: merged by index
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( source, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        CAssetInstanceBatch::TInstanceBatchVector metadata;
        ASSERT_TRUE( CConversionSidecar::ReadInstanceBatches( parsed, metadata ) && 1 == metadata.size() );
        CAssetInstanceBatch merged = metadata[ 0 ];
        merged.transforms = read.transforms;
        ASSERT_TRUE( "assets/Bush" == merged.source && Near( 300.0f, merged.cullEnd ) && !merged.castShadows && 0 == merged.foliageType );
        ASSERT_TRUE( 3 == merged.GetInstanceCount() && (Int32) merged.node == result.FindNode( "Bushes" ) );
        CAssetFoliageType::TFoliageTypeVector types;
        CAssetGrassType::TGrassTypeVector grassTypes;
        ASSERT_TRUE( CConversionSidecar::ReadFoliageTypes( parsed, types, grassTypes ) && 1 == types.size() && 1 == grassTypes.size() && "Bush" == types[ 0 ].name );

        ASSERT_TRUE( ReadVfsText( "work/batch/out/bushes.gltf" ).HasSubstr( "GUCEF_instance_batch" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstanceBatch: a scene without batches writes no extension and no entry in extensionsUsed" )
    try
    {
        MakeWorkFolder( "nobatch" );
        CAssetScene plain;
        BuildTriangleScene( plain, "plain" );
        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( plain, "work/nobatch/out", result, report ) );
        ASSERT_TRUE( ReadVfsText( "work/nobatch/out/plain.gltf" ).HasSubstr( "GUCEF_instance_batch" ) < 0 );
        ASSERT_TRUE( result.instanceBatches.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstanceBatch: a batch without instances keeps its index, the second batch of a node is left out with a warning" )
    try
    {
        MakeWorkFolder( "batchedge" );
        CAssetScene source;
        BuildBatchScene( source, "edge" );
        const UInt32 emptyNode = source.AddNode( "Empty" );
        CAssetInstanceBatch none;
        none.name = "none";
        none.node = emptyNode;
        source.instanceBatches.push_back( none );
        CAssetInstanceBatch twin = source.instanceBatches[ 0 ];
        twin.name = "twin";
        source.instanceBatches.push_back( twin );

        CConversionReport report;
        CAssetScene result;
        ASSERT_TRUE( RoundTrip( source, "work/batchedge/out", result, report ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateWithCgltf( WorkDiskPath( "batchedge/out/edge.gltf" ), problem ) );
        ASSERT_TRUE( 2 == result.instanceBatches.size() );
        ASSERT_TRUE( 3 == result.instanceBatches[ 0 ].GetInstanceCount() && 0 == result.instanceBatches[ 1 ].GetInstanceCount() );
        ASSERT_TRUE( (Int32) result.instanceBatches[ 1 ].node == result.FindNode( "Empty" ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_WARNING ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
