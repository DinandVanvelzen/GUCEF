/*
 *  AssetConverterLib_TestApp: The runtime virtual texture volumes of the intermediate model: serialisation, the sidecar, node removal, the summary and the normaliser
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetRuntimeVirtualTexture.h"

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

CAssetRuntimeVirtualTextureVolume
MakeVolume( Int32 node, Int32 terrainNode )
{
    CAssetRuntimeVirtualTextureVolume volume;
    volume.name = "RVT_Main";
    volume.node = node;
    volume.size[ 0 ] = 100.0f; volume.size[ 1 ] = 200.0f; volume.size[ 2 ] = 300.0f;
    volume.kind = CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE;
    volume.terrainNode = terrainNode;
    volume.levels = 5;
    volume.resolution = 2048;
    volume.firstLevelSide = 50.0f;
    volume.mipCount = 3;
    volume.isCompressed = false;
    volume.extras.SetAttribute( "materialType", "BaseColor_Normal_Roughness" );
    return volume;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetRuntimeVirtualTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RuntimeVirtualTexture" );

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: a volume survives Serialize and Deserialize, also through the JSON text, and a default volume writes only its node, name, size and kind" )
    try
    {
        const CAssetRuntimeVirtualTextureVolume volume = MakeVolume( 3, 1 );
        CORE::CDataNode node( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( volume.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetRuntimeVirtualTextureVolume back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( "RVT_Main" == back.name && 3 == back.node && 1 == back.terrainNode );
        ASSERT_TRUE( Near( 100.0f, back.size[ 0 ] ) && Near( 200.0f, back.size[ 1 ] ) && Near( 300.0f, back.size[ 2 ] ) );
        ASSERT_TRUE( CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE == back.kind && back.HasWorldHeight() && back.HasSurface() );
        ASSERT_TRUE( 5 == back.levels && 2048 == back.resolution && Near( 50.0f, back.firstLevelSide ) && 3 == back.mipCount && !back.isCompressed );
        ASSERT_TRUE( "BaseColor_Normal_Roughness" == back.extras.GetAttributeValueOrChildValueByName( "materialType" ).AsString() );

        CAssetRuntimeVirtualTextureVolume plain;
        plain.name = "Plain";
        plain.node = 0;
        CORE::CDataNode plainNode( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) );
        ASSERT_FALSE( plainNode.IsAttribute( "levels" ) || plainNode.IsAttribute( "resolution" ) || plainNode.IsAttribute( "firstLevelSide" ) || plainNode.IsAttribute( "terrainNode" ) || plainNode.IsAttribute( "mips" ) || plainNode.IsAttribute( "compressed" ) );
        ASSERT_TRUE( GUCEF_NULL == plainNode.FindChild( "extras" ) );
        CAssetRuntimeVirtualTextureVolume plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) && plainBack.HasWorldHeight() && !plainBack.HasSurface() && -1 == plainBack.terrainNode && 0 == plainBack.levels && 0 == plainBack.mipCount && plainBack.isCompressed );

        // a kind that is none of the three is refused, the kinds have their names
        CORE::CDataNode unknown( "volume", GUCEF_DATATYPE_OBJECT );
        unknown.SetAttribute( "kind", "displacement" );
        ASSERT_FALSE( plainBack.Deserialize( unknown ) );
        ASSERT_TRUE( "worldHeight" == CAssetRuntimeVirtualTextureVolume::GetKindName( CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT ) );
        ASSERT_TRUE( "surface" == CAssetRuntimeVirtualTextureVolume::GetKindName( CAssetRuntimeVirtualTextureVolume::KIND_SURFACE ) );
        ASSERT_TRUE( "worldHeight+surface" == CAssetRuntimeVirtualTextureVolume::GetKindName( CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT_AND_SURFACE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: the sidecar lists the volumes with node and terrain node names, the summary counts them and removing nodes follows them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 terrain = scene.AddNode( "Terrain", 0 );
        const UInt32 other = scene.AddNode( "Other", 0 );
        const UInt32 first = scene.AddNode( "VolumeA", 0 );
        const UInt32 second = scene.AddNode( "VolumeB", 0 );
        scene.runtimeVirtualTextureVolumes.push_back( MakeVolume( (Int32) first, (Int32) terrain ) );
        CAssetRuntimeVirtualTextureVolume surface = MakeVolume( (Int32) second, -1 );
        surface.name = "RVT_Surface";
        surface.kind = CAssetRuntimeVirtualTextureVolume::KIND_SURFACE;
        scene.runtimeVirtualTextureVolumes.push_back( surface );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* list = parsed.FindChild( "runtimeVirtualTextureVolumes" );
        ASSERT_TRUE( GUCEF_NULL != list );
        const CORE::CDataNode* a = list->GetFirstChild();
        const CORE::CDataNode* b = a->GetNext();
        ASSERT_TRUE( "VolumeA" == a->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() && "Terrain" == a->GetAttributeValueOrChildValueByName( "terrainNodeName" ).AsString() );
        ASSERT_TRUE( "VolumeB" == b->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() && !b->IsAttribute( "terrainNodeName" ) );
        CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector volumes;
        ASSERT_TRUE( CConversionSidecar::ReadRuntimeVirtualTextureVolumes( parsed, volumes ) && 2 == volumes.size() );
        ASSERT_TRUE( (Int32) first == volumes[ 0 ].node && (Int32) terrain == volumes[ 0 ].terrainNode && "RVT_Main" == volumes[ 0 ].name );
        ASSERT_TRUE( CAssetRuntimeVirtualTextureVolume::KIND_SURFACE == volumes[ 1 ].kind && "RVT_Surface" == volumes[ 1 ].name );
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 2 == summary->GetAttributeValueOrChildValueByName( "runtimeVirtualTextureVolumes" ).AsUInt32( 0 ) );

        // a scene without volumes has no list and no summary entry
        CAssetScene empty;
        empty.AddNode( "Root" );
        CORE::CDataNode emptySidecar;
        CConversionSidecar::Build( empty, entry, CORE::CString::StringVector(), "licence", context, "intermediate", emptySidecar );
        ASSERT_TRUE( GUCEF_NULL == emptySidecar.FindChild( "runtimeVirtualTextureVolumes" ) );
        ASSERT_TRUE( !emptySidecar.FindChild( "summary" )->IsAttribute( "runtimeVirtualTextureVolumes" ) );

        // the volume of a removed node goes, the others follow the node indices, a removed terrain node leaves the volume without terrain
        CAssetScene::TUInt32Set removeOther;
        removeOther.insert( other );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeOther ) );
        ASSERT_TRUE( 2 == scene.runtimeVirtualTextureVolumes.size() );
        ASSERT_TRUE( "VolumeA" == scene.nodes[ scene.runtimeVirtualTextureVolumes[ 0 ].node ].name && "Terrain" == scene.nodes[ scene.runtimeVirtualTextureVolumes[ 0 ].terrainNode ].name );
        ASSERT_TRUE( "VolumeB" == scene.nodes[ scene.runtimeVirtualTextureVolumes[ 1 ].node ].name );
        CAssetScene::TUInt32Set removeTerrain;
        removeTerrain.insert( terrain );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeTerrain ) );
        ASSERT_TRUE( 2 == scene.runtimeVirtualTextureVolumes.size() && -1 == scene.runtimeVirtualTextureVolumes[ 0 ].terrainNode );
        ASSERT_TRUE( "VolumeA" == scene.nodes[ scene.runtimeVirtualTextureVolumes[ 0 ].node ].name );
        CAssetScene::TUInt32Set removeVolume;
        removeVolume.insert( (UInt32) scene.FindNode( "VolumeA" ) );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeVolume ) );
        ASSERT_TRUE( 1 == scene.runtimeVirtualTextureVolumes.size() && "RVT_Surface" == scene.runtimeVirtualTextureVolumes[ 0 ].name );
        ASSERT_TRUE( "VolumeB" == scene.nodes[ scene.runtimeVirtualTextureVolumes[ 0 ].node ].name );

        // the clone of a subtree does not copy the volume: a volume covers one box
        CAssetScene cloned;
        cloned.AddNode( "Root" );
        const UInt32 volumeNode = cloned.AddNode( "Volume", 0 );
        cloned.runtimeVirtualTextureVolumes.push_back( MakeVolume( (Int32) volumeNode, -1 ) );
        UInt32 newRoot = 0;
        ASSERT_TRUE( cloned.CloneSubtree( volumeNode, 0, newRoot ) );
        ASSERT_TRUE( 1 == cloned.runtimeVirtualTextureVolumes.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture: the normaliser scales the size and the first level side with the units and brings the size to the axes of the target" )
    try
    {
        CAssetScene scene;
        scene.coordinateSystem = MATH::CCoordinateSystem::Unreal();
        scene.AddNode( "Root" );
        CAssetRuntimeVirtualTextureVolume volume = MakeVolume( 0, -1 );
        scene.runtimeVirtualTextureVolumes.push_back( volume );
        CConversionReport report;
        report.SelectAsset( "rvt.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        const CAssetRuntimeVirtualTextureVolume& converted = scene.runtimeVirtualTextureVolumes[ 0 ];
        // centimetres to metres; the lengths are those of the source axes, in the order of the target axes
        ASSERT_TRUE( Near( 0.5f, converted.firstLevelSide ) );
        Float32 sorted[ 3 ] = { converted.size[ 0 ], converted.size[ 1 ], converted.size[ 2 ] };
        for ( UInt32 i=0; i<3; ++i )
            for ( UInt32 j=i+1; j<3; ++j )
                if ( sorted[ j ] < sorted[ i ] )
                {
                    const Float32 swap = sorted[ i ]; sorted[ i ] = sorted[ j ]; sorted[ j ] = swap;
                }
        ASSERT_TRUE( Near( 1.0f, sorted[ 0 ] ) && Near( 2.0f, sorted[ 1 ] ) && Near( 3.0f, sorted[ 2 ] ) );
        // Unreal x (forward), y (right) and z (up) are the axes z, x and y of the intermediate: right 200, up 300, forward 100
        ASSERT_TRUE( Near( 2.0f, converted.size[ 0 ] ) && Near( 3.0f, converted.size[ 1 ] ) && Near( 1.0f, converted.size[ 2 ] ) );

        // the conversion without a change of axes only scales
        CAssetRuntimeVirtualTextureVolume scaled = MakeVolume( 0, -1 );
        scaled.ScaleDistances( 0.01f );
        ASSERT_TRUE( Near( 1.0f, scaled.size[ 0 ] ) && Near( 2.0f, scaled.size[ 1 ] ) && Near( 3.0f, scaled.size[ 2 ] ) && Near( 0.5f, scaled.firstLevelSide ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
