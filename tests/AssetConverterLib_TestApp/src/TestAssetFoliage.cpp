/*
 *  AssetConverterLib_TestApp: Tests of the foliage of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#include "AssetConverterLib_CAssetFoliageType.h"
#define ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H
#endif /* ASSETCONVERTERLIB_CASSETFOLIAGETYPE_H ? */

#include <math.h>

#include "TestAssetConverterSupport.h"
#include "TestAssetFoliage.h"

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

CAssetFoliageType
MakeFoliageType( void )
{
    CAssetFoliageType type;
    type.name = "Bush";
    type.mesh = "assets/Bush";
    type.overrideMaterials.push_back( "" );
    type.overrideMaterials.push_back( "assets/Leaf" );
    type.density = 0.0005f;
    type.radius = 50.0f;
    type.scaling = CAssetFoliageType::SCALING_LOCKXY;
    type.scaleMin[ 0 ] = 0.5f; type.scaleMin[ 1 ] = 0.6f; type.scaleMin[ 2 ] = 0.7f;
    type.scaleMax[ 0 ] = 1.5f; type.scaleMax[ 1 ] = 1.6f; type.scaleMax[ 2 ] = 1.7f;
    type.alignToNormal = true;
    type.alignMaxAngle = 30.0f;
    type.randomYaw = true;
    type.randomPitchAngle = 5.0f;
    type.groundSlopeMin = 1.0f;
    type.groundSlopeMax = 45.0f;
    type.heightMin = -100.0f;
    type.heightMax = 2000.0f;
    type.zOffsetMin = -2.0f;
    type.zOffsetMax = 3.0f;
    type.cullStart = 1000.0f;
    type.cullEnd = 5000.0f;
    type.windDisableDistance = 3000.0f;
    type.castShadows = false;
    type.collisionProfile = "NoCollision";
    type.includeLayers.push_back( "Grass" );
    type.includeLayers.push_back( "Soil" );
    type.excludeLayers.push_back( "Rock" );
    type.minimumLayerWeight = 0.25f;
    type.minimumExclusionLayerWeight = 0.5f;
    type.useGrid = true;
    type.placementJitter = 0.75f;
    type.extras.SetAttribute( "numSteps", (UInt32) 3 );
    return type;
}

bool
SameFoliageType( const CAssetFoliageType& a, const CAssetFoliageType& b )
{
    for ( UInt32 i=0; i<3; ++i )
        if ( !Near( a.scaleMin[ i ], b.scaleMin[ i ] ) || !Near( a.scaleMax[ i ], b.scaleMax[ i ] ) )
            return false;
    return a.name == b.name && a.mesh == b.mesh && a.overrideMaterials == b.overrideMaterials &&
           Near( a.density, b.density, 1e-9f ) && Near( a.radius, b.radius ) && a.scaling == b.scaling &&
           a.alignToNormal == b.alignToNormal && Near( a.alignMaxAngle, b.alignMaxAngle ) &&
           a.randomYaw == b.randomYaw && Near( a.randomPitchAngle, b.randomPitchAngle ) &&
           Near( a.groundSlopeMin, b.groundSlopeMin ) && Near( a.groundSlopeMax, b.groundSlopeMax ) &&
           Near( a.heightMin, b.heightMin ) && Near( a.heightMax, b.heightMax ) &&
           Near( a.zOffsetMin, b.zOffsetMin ) && Near( a.zOffsetMax, b.zOffsetMax ) &&
           Near( a.cullStart, b.cullStart ) && Near( a.cullEnd, b.cullEnd ) && Near( a.windDisableDistance, b.windDisableDistance ) &&
           a.castShadows == b.castShadows && a.collisionProfile == b.collisionProfile &&
           a.includeLayers == b.includeLayers && a.excludeLayers == b.excludeLayers &&
           Near( a.minimumLayerWeight, b.minimumLayerWeight ) && Near( a.minimumExclusionLayerWeight, b.minimumExclusionLayerWeight ) &&
           a.useGrid == b.useGrid && Near( a.placementJitter, b.placementJitter ) &&
           3 == a.extras.GetAttributeValueOrChildValueByName( "numSteps" ).AsUInt32( 0 ) &&
           3 == b.extras.GetAttributeValueOrChildValueByName( "numSteps" ).AsUInt32( 0 );
}

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres */
MATH::CCoordinateSystem
MakeStaticMeshSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

bool
SameQuaternion( const Float32 a[ 4 ], const MATH::TFloat32Quaternion& b )
{
    const Float32 dot = a[ 0 ] * b.x + a[ 1 ] * b.y + a[ 2 ] * b.z + a[ 3 ] * b.w;
    return fabs( fabs( dot ) - 1.0f ) < 1e-5f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetFoliageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Foliage: a foliage type with every field set survives Serialize and Deserialize, a fresh one has the defaults" )
    try
    {
        const CAssetFoliageType type = MakeFoliageType();
        CORE::CDataNode node( "type", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( type.Serialize( node ) );
        CAssetFoliageType back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( SameFoliageType( type, back ) );

        const CAssetFoliageType fresh;
        ASSERT_TRUE( Near( 0.0f, fresh.density ) && Near( 1.0f, fresh.scaleMin[ 2 ] ) && Near( 1.0f, fresh.scaleMax[ 0 ] ) );
        ASSERT_TRUE( Near( 0.0f, fresh.cullEnd ) && fresh.castShadows && !fresh.useGrid && Near( 0.0f, fresh.placementJitter ) );

        CORE::CDataNode broken( "type", GUCEF_DATATYPE_OBJECT );
        broken.SetAttribute( "scaling", "diagonal" );
        CAssetFoliageType untouched = type;
        ASSERT_FALSE( untouched.Deserialize( broken ) );
        ASSERT_TRUE( SameFoliageType( type, untouched ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: every scaling mode has a name that comes back" )
    try
    {
        const CAssetFoliageType::TScaling modes[] = { CAssetFoliageType::SCALING_UNIFORM, CAssetFoliageType::SCALING_FREE,
                                                      CAssetFoliageType::SCALING_LOCKXY, CAssetFoliageType::SCALING_LOCKXZ,
                                                      CAssetFoliageType::SCALING_LOCKYZ };
        for ( UInt32 i=0; i<5; ++i )
        {
            CAssetFoliageType type;
            type.scaling = modes[ i ];
            CORE::CDataNode node( "type", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( type.Serialize( node ) );
            CAssetFoliageType back;
            back.scaling = CAssetFoliageType::SCALING_UNIFORM == modes[ i ] ? CAssetFoliageType::SCALING_FREE : CAssetFoliageType::SCALING_UNIFORM;
            ASSERT_TRUE( back.Deserialize( node ) && modes[ i ] == back.scaling );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a grass type with two varieties survives Serialize and Deserialize" )
    try
    {
        CAssetGrassType grass;
        grass.name = "Meadow";
        grass.varieties.push_back( MakeFoliageType() );
        grass.varieties.push_back( CAssetFoliageType() );
        grass.varieties[ 1 ].name = "Tuft";
        grass.varieties[ 1 ].density = 3.0f;
        grass.extras.SetAttribute( "tag", "a" );
        CORE::CDataNode node( "grass", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( grass.Serialize( node ) );
        CAssetGrassType back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( "Meadow" == back.name && 2 == back.varieties.size() );
        ASSERT_TRUE( SameFoliageType( grass.varieties[ 0 ], back.varieties[ 0 ] ) );
        ASSERT_TRUE( "Tuft" == back.varieties[ 1 ].name && Near( 3.0f, back.varieties[ 1 ].density ) );
        ASSERT_TRUE( "a" == back.extras.GetAttributeValueOrChildValueByName( "tag" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: instance batch keeps the transforms, counts them and finds the bounds" )
    try
    {
        CAssetInstanceBatch batch;
        Float32 min[ 3 ], max[ 3 ];
        ASSERT_FALSE( batch.GetPositionBounds( min, max ) );
        ASSERT_TRUE( 0 == batch.GetInstanceCount() );

        const Float32 t0[ 3 ] = { 1.0f, 2.0f, 3.0f };
        const Float32 r0[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const Float32 s0[ 3 ] = { 1.0f, 1.0f, 1.0f };
        const Float32 t1[ 3 ] = { -4.0f, 5.0f, 0.0f };
        const Float32 r1[ 4 ] = { 0.0f, 0.7071068f, 0.0f, 0.7071068f };
        const Float32 s1[ 3 ] = { 2.0f, 3.0f, 4.0f };
        batch.AddInstance( t0, r0, s0 );
        batch.AddInstance( t1, r1, s1 );
        ASSERT_TRUE( 2 == batch.GetInstanceCount() && 20 == batch.transforms.size() );

        Float32 t[ 3 ], r[ 4 ], s[ 3 ];
        batch.GetInstance( 1, t, r, s );
        ASSERT_TRUE( Near( -4.0f, t[ 0 ] ) && Near( 5.0f, t[ 1 ] ) && Near( 0.0f, t[ 2 ] ) );
        ASSERT_TRUE( Near( 0.7071068f, r[ 1 ] ) && Near( 0.7071068f, r[ 3 ] ) && Near( 2.0f, s[ 0 ] ) && Near( 4.0f, s[ 2 ] ) );
        batch.GetInstance( 0, t, r, s );
        ASSERT_TRUE( Near( 1.0f, t[ 0 ] ) && Near( 1.0f, r[ 3 ] ) );
        t[ 0 ] = 77.0f;
        batch.GetInstance( 2, t, r, s );
        ASSERT_TRUE( Near( 77.0f, t[ 0 ] ) );

        ASSERT_TRUE( batch.GetPositionBounds( min, max ) );
        ASSERT_TRUE( Near( -4.0f, min[ 0 ] ) && Near( 2.0f, min[ 1 ] ) && Near( 0.0f, min[ 2 ] ) );
        ASSERT_TRUE( Near( 1.0f, max[ 0 ] ) && Near( 5.0f, max[ 1 ] ) && Near( 3.0f, max[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the metadata of an instance batch survives without the transforms" )
    try
    {
        CAssetInstanceBatch batch;
        batch.name = "Bushes";
        batch.node = 4;
        batch.source = "assets/Bush";
        batch.mesh = 2;
        batch.foliageType = 1;
        batch.overrideMaterials.push_back( "assets/Leaf" );
        batch.cullStart = 100.0f;
        batch.cullEnd = 300.0f;
        batch.windDisableDistance = 150.0f;
        batch.castShadows = false;
        batch.extras.SetAttribute( "skipped", (UInt32) 5 );
        const Float32 t[ 3 ] = { 0.0f, 0.0f, 0.0f }, r[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f }, s[ 3 ] = { 1.0f, 1.0f, 1.0f };
        batch.AddInstance( t, r, s );
        batch.AddInstance( t, r, s );
        CORE::CDataNode node( "batch", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( batch.SerializeMetadata( node ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "count" ).AsUInt32( 0 ) );

        CAssetInstanceBatch back;
        ASSERT_TRUE( back.DeserializeMetadata( node ) );
        ASSERT_TRUE( "Bushes" == back.name && 4 == back.node && "assets/Bush" == back.source && 2 == back.mesh && 1 == back.foliageType );
        ASSERT_TRUE( 1 == back.overrideMaterials.size() && "assets/Leaf" == back.overrideMaterials[ 0 ] );
        ASSERT_TRUE( Near( 100.0f, back.cullStart ) && Near( 300.0f, back.cullEnd ) && Near( 150.0f, back.windDisableDistance ) && !back.castShadows );
        ASSERT_TRUE( 5 == back.extras.GetAttributeValueOrChildValueByName( "skipped" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 0 == back.GetInstanceCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the normaliser converts a placement rule with the density per square unit" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        CAssetFoliageType type;
        type.radius = 50.0f;
        type.density = 0.0001f;
        type.cullEnd = 20000.0f;
        type.heightMax = 1000.0f;
        scene.m_foliageTypes.push_back( type );
        CAssetGrassType grass;
        grass.varieties.push_back( type );
        scene.m_grassTypes.push_back( grass );
        scene.AddNode( "Root" );
        CConversionReport report;
        report.SelectAsset( "foliage.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( Near( 0.5f, scene.m_foliageTypes[ 0 ].radius ) && Near( 1.0f, scene.m_foliageTypes[ 0 ].density ) );
        ASSERT_TRUE( Near( 200.0f, scene.m_foliageTypes[ 0 ].cullEnd ) && Near( 10.0f, scene.m_foliageTypes[ 0 ].heightMax ) );
        ASSERT_TRUE( Near( 0.5f, scene.m_grassTypes[ 0 ].varieties[ 0 ].radius ) && Near( 1.0f, scene.m_grassTypes[ 0 ].varieties[ 0 ].density ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the normaliser moves the instances of a batch like the transform of a node" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        const UInt32 batchNode = scene.AddNode( "Batch" );
        const UInt32 reference = scene.AddNode( "Reference" );
        const Float32 t[ 3 ] = { 100.0f, 200.0f, 300.0f };
        const Float32 r[ 4 ] = { 0.0f, 0.0f, 0.7071068f, 0.7071068f };
        const Float32 s[ 3 ] = { 1.0f, 2.0f, 3.0f };
        scene.m_nodes[ reference ].transform.position = MATH::TFloat32Transform3D::TPositionVector( t[ 0 ], t[ 1 ], t[ 2 ] );
        scene.m_nodes[ reference ].transform.rotation = MATH::TFloat32Quaternion::FromXYZW( r[ 0 ], r[ 1 ], r[ 2 ], r[ 3 ] );
        scene.m_nodes[ reference ].transform.scale = MATH::TFloat32Vector3D( s[ 0 ], s[ 1 ], s[ 2 ] );
        CAssetInstanceBatch batch;
        batch.node = batchNode;
        batch.cullEnd = 30000.0f;
        batch.windDisableDistance = 10000.0f;
        batch.AddInstance( t, r, s );
        scene.m_instanceBatches.push_back( batch );

        CConversionReport report;
        report.SelectAsset( "foliage.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( 1 == scene.m_instanceBatches.size() && 1 == scene.m_instanceBatches[ 0 ].GetInstanceCount() );
        Float32 ct[ 3 ], cr[ 4 ], cs[ 3 ];
        scene.m_instanceBatches[ 0 ].GetInstance( 0, ct, cr, cs );
        const MATH::TFloat32Transform3D& expected = scene.m_nodes[ reference ].transform;
        ASSERT_TRUE( Near( expected.position.x, ct[ 0 ] ) && Near( expected.position.y, ct[ 1 ] ) && Near( expected.position.z, ct[ 2 ] ) );
        ASSERT_TRUE( SameQuaternion( cr, expected.rotation ) );
        ASSERT_TRUE( Near( expected.scale.x, cs[ 0 ], 1e-6f ) && Near( expected.scale.y, cs[ 1 ], 1e-6f ) && Near( expected.scale.z, cs[ 2 ], 1e-6f ) );
        ASSERT_TRUE( Near( 300.0f, scene.m_instanceBatches[ 0 ].cullEnd ) && Near( 100.0f, scene.m_instanceBatches[ 0 ].windDisableDistance ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: removing nodes removes the batches of those nodes and shifts the others" )
    try
    {
        CAssetScene scene;
        const UInt32 a = scene.AddNode( "A" );
        const UInt32 b = scene.AddNode( "B" );
        const UInt32 c = scene.AddNode( "C" );
        CAssetInstanceBatch batchB;
        batchB.name = "onB";
        batchB.node = b;
        CAssetInstanceBatch batchC;
        batchC.name = "onC";
        batchC.node = c;
        scene.m_instanceBatches.push_back( batchB );
        scene.m_instanceBatches.push_back( batchC );

        CAssetScene::TUInt32Set removal;
        removal.insert( a );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removal ) );
        ASSERT_TRUE( 2 == scene.m_instanceBatches.size() && 0 == scene.m_instanceBatches[ 0 ].node && 1 == scene.m_instanceBatches[ 1 ].node );
        ASSERT_TRUE( scene.IsInstanceBatchNode( 0 ) && scene.IsInstanceBatchNode( 1 ) );

        removal.clear();
        removal.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removal ) );
        ASSERT_TRUE( 1 == scene.m_instanceBatches.size() && "onC" == scene.m_instanceBatches[ 0 ].name && 0 == scene.m_instanceBatches[ 0 ].node );
        ASSERT_FALSE( scene.IsInstanceBatchNode( 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a batch counts as a user of its mesh and follows the mesh indices" )
    try
    {
        CAssetScene scene;
        const UInt32 node = scene.AddNode( "Root" );
        scene.m_meshes.push_back( CAssetMesh() );
        scene.m_meshes.push_back( CAssetMesh() );
        CAssetInstanceBatch batch;
        batch.node = node;
        batch.mesh = 1;
        scene.m_instanceBatches.push_back( batch );
        ASSERT_FALSE( scene.IsMeshUsed( 0 ) );
        ASSERT_TRUE( scene.IsMeshUsed( 1 ) );
        ASSERT_TRUE( 1 == scene.RemoveUnusedMeshes() );
        ASSERT_TRUE( 1 == scene.m_meshes.size() && 0 == scene.m_instanceBatches[ 0 ].mesh );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: PruneEmptyNodes keeps an empty node that an instance batch names" )
    try
    {
        CAssetScene scene;
        const UInt32 root = scene.AddNode( "Root" );
        const UInt32 batchNode = scene.AddNode( "Batch", (Int32) root );
        scene.AddNode( "Empty", (Int32) root );
        CAssetInstanceBatch batch;
        batch.node = batchNode;
        scene.m_instanceBatches.push_back( batch );
        CPruneEmptyNodesPostProcessor prune;
        CConversionReport report;
        report.SelectAsset( "foliage.stub" );
        ASSERT_TRUE( prune.Process( scene, CORE::CDataNode(), report ) );
        ASSERT_TRUE( 2 == scene.m_nodes.size() && scene.FindNode( "Batch" ) >= 0 && scene.FindNode( "Empty" ) < 0 );
        ASSERT_TRUE( 1 == scene.m_instanceBatches.size() && (Int32) scene.m_instanceBatches[ 0 ].node == scene.FindNode( "Batch" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the summary counts types, grass types, batches and instances, and writes them only when present" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        CAssetSceneSummary empty;
        empty.Compute( scene );
        CORE::CDataNode emptyNode( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( empty.Serialize( emptyNode ) );
        ASSERT_FALSE( emptyNode.IsAttribute( "foliageTypes" ) || emptyNode.IsAttribute( "grassTypes" ) || emptyNode.IsAttribute( "instanceBatches" ) || emptyNode.IsAttribute( "instances" ) );

        scene.m_foliageTypes.push_back( CAssetFoliageType() );
        scene.m_foliageTypes.push_back( CAssetFoliageType() );
        scene.m_grassTypes.push_back( CAssetGrassType() );
        CAssetInstanceBatch batch;
        const Float32 t[ 3 ] = { 0.0f, 0.0f, 0.0f }, r[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f }, s[ 3 ] = { 1.0f, 1.0f, 1.0f };
        batch.AddInstance( t, r, s );
        batch.AddInstance( t, r, s );
        batch.AddInstance( t, r, s );
        scene.m_instanceBatches.push_back( batch );
        scene.m_instanceBatches.push_back( batch );
        CAssetSceneSummary summary;
        summary.Compute( scene );
        ASSERT_TRUE( 2 == summary.foliageTypeCount && 1 == summary.grassTypeCount && 2 == summary.instanceBatchCount && 6 == summary.instanceCount );
        CORE::CDataNode node( "summary", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( summary.Serialize( node ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "foliageTypes" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 1 == node.GetAttributeValueOrChildValueByName( "grassTypes" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 2 == node.GetAttributeValueOrChildValueByName( "instanceBatches" ).AsUInt32( 0 ) );
        ASSERT_TRUE( 6 == node.GetAttributeValueOrChildValueByName( "instances" ).AsUInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: the sidecar lists the types, grass types and the metadata of the batches, and reads them back" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 batchNode = scene.AddNode( "Bushes", 0 );
        scene.m_foliageTypes.push_back( MakeFoliageType() );
        CAssetGrassType grass;
        grass.name = "Meadow";
        grass.varieties.push_back( MakeFoliageType() );
        grass.varieties.push_back( CAssetFoliageType() );
        scene.m_grassTypes.push_back( grass );
        CAssetInstanceBatch batch;
        batch.name = "Bushes";
        batch.node = batchNode;
        batch.source = "assets/Bush";
        batch.foliageType = 0;
        batch.cullEnd = 300.0f;
        batch.castShadows = false;
        const Float32 t[ 3 ] = { 1.0f, 2.0f, 3.0f }, r[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f }, s[ 3 ] = { 1.0f, 1.0f, 1.0f };
        batch.AddInstance( t, r, s );
        batch.AddInstance( t, r, s );
        batch.AddInstance( t, r, s );
        scene.m_instanceBatches.push_back( batch );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );

        CAssetFoliageType::TFoliageTypeVector types;
        CAssetGrassType::TGrassTypeVector grassTypes;
        ASSERT_TRUE( CConversionSidecar::ReadFoliageTypes( parsed, types, grassTypes ) );
        ASSERT_TRUE( 1 == types.size() && 1 == grassTypes.size() && 2 == grassTypes[ 0 ].varieties.size() );
        ASSERT_TRUE( SameFoliageType( MakeFoliageType(), types[ 0 ] ) && SameFoliageType( MakeFoliageType(), grassTypes[ 0 ].varieties[ 0 ] ) );

        CAssetInstanceBatch::TInstanceBatchVector batches;
        ASSERT_TRUE( CConversionSidecar::ReadInstanceBatches( parsed, batches ) );
        ASSERT_TRUE( 1 == batches.size() && "Bushes" == batches[ 0 ].name && batchNode == batches[ 0 ].node && "assets/Bush" == batches[ 0 ].source );
        ASSERT_TRUE( 0 == batches[ 0 ].foliageType && Near( 300.0f, batches[ 0 ].cullEnd ) && !batches[ 0 ].castShadows && 0 == batches[ 0 ].GetInstanceCount() );
        const CORE::CDataNode* entryNode = parsed.FindChild( "instanceBatches" )->GetFirstChild();
        ASSERT_TRUE( 3 == entryNode->GetAttributeValueOrChildValueByName( "count" ).AsUInt32( 0 ) );
        ASSERT_TRUE( "Bushes" == entryNode->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() );
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 3 == summary->GetAttributeValueOrChildValueByName( "instances" ).AsUInt32( 0 ) );

        // a scene without foliage writes no lists
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "foliageTypes" ) && GUCEF_NULL == plainSidecar.FindChild( "grassTypes" ) && GUCEF_NULL == plainSidecar.FindChild( "instanceBatches" ) );
        ASSERT_TRUE( CConversionSidecar::ReadFoliageTypes( plainSidecar, types, grassTypes ) && types.empty() && grassTypes.empty() );
        ASSERT_TRUE( CConversionSidecar::ReadInstanceBatches( plainSidecar, batches ) && batches.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
