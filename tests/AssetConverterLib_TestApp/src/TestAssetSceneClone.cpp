/*
 *  AssetConverterLib_TestApp: Tests of cloning and re-parenting of subtrees of a scene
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

#include "AssetConverterLib.h"
#include "TestAssetConverterSupport.h"
#include "TestAssetSceneClone.h"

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

/**
 *  Root(0), Other(1) and Holder(2) under the root, below Holder: Lod0(3), Lod1(4) and Lamp(5), a LOD group over 3 and 4,
 *  a box collider on Holder, meshes 0 and 1 on the LOD nodes, light 0 on Lamp, extras on Holder
 */
void
BuildHolderScene( CAssetScene& scene )
{
    scene.AddNode( "Root" );
    scene.AddNode( "Other", 0 );
    const UInt32 holder = scene.AddNode( "Holder", 0 );
    const UInt32 lod0 = scene.AddNode( "Lod0", holder );
    const UInt32 lod1 = scene.AddNode( "Lod1", holder );
    const UInt32 lamp = scene.AddNode( "Lamp", holder );
    scene.m_meshes.push_back( CAssetMesh() );
    scene.m_meshes.push_back( CAssetMesh() );
    scene.m_lights.push_back( CAssetLight() );
    scene.m_nodes[ lod0 ].mesh = 0;
    scene.m_nodes[ lod1 ].mesh = 1;
    scene.m_nodes[ lamp ].light = 0;
    scene.m_nodes[ lamp ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 1.0f, 2.0f, 3.0f );
    CAssetLodGroup group;
    group.m_name = "Group";
    group.AddLevel( lod0, 0.5f );
    group.AddLevel( lod1, 0.1f );
    scene.m_lodGroups.push_back( group );
    scene.m_nodes[ lod0 ].lodGroup = 0;
    scene.m_nodes[ lod1 ].lodGroup = 0;
    CAssetCollider collider;
    collider.shape = COLLIDERSHAPE_BOX;
    collider.halfExtents[ 0 ] = 1.0f; collider.halfExtents[ 1 ] = 2.0f; collider.halfExtents[ 2 ] = 3.0f;
    scene.m_nodes[ holder ].colliders.push_back( collider );
    scene.m_nodes[ holder ].extras.SetAttribute( "unrealName", "Holder_C_1" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetSceneCloneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "LodGroup: generated levels, screen size mode, source group and continuous detail settings round trip through the settings and the sidecar; the LOD policy defaults to auto" )
    try
    {
        CAssetScene scene;
        const UInt32 ball = scene.AddNode( "Ball" );
        const UInt32 high = scene.AddNode( "Crate_LOD0" );
        const UInt32 low = scene.AddNode( "Crate_LOD1" );
        CAssetLodGroup generated;
        generated.m_name = "Ball";
        generated.AddLevel( ball, 1.0f );
        generated.m_autoScreenSize = true;
        generated.m_sourceGroup = "Foliage";
        generated.m_nanite = true;
        generated.m_extras.SetAttribute( "FallbackTarget", "PercentTriangles" );
        CAssetLodGroup::SGeneratedLevel level;
        level.lodIndex = 1; level.baseLevel = 0; level.percentTriangles = 0.5f; level.percentVertices = 0.75f; level.pixelError = 10.0f; level.criterion = "any"; level.screenRelativeHeight = 0.4f;
        generated.m_generated.push_back( level );
        level.lodIndex = 2; level.baseLevel = 1; level.percentTriangles = 0.25f; level.percentVertices = 1.0f; level.maxDeviation = 2.5f; level.criterion = "triangles"; level.screenRelativeHeight = -1.0f;
        generated.m_generated.push_back( level );
        CAssetLodGroup authored;
        authored.m_name = "Crate";
        authored.AddLevel( high, 0.6f );
        authored.AddLevel( low, 0.2f );
        scene.m_lodGroups.push_back( generated );
        scene.m_lodGroups.push_back( authored );

        CAssetLodGroup read;
        CORE::CDataNode node;
        generated.SerializeSettings( node );
        read.DeserializeSettings( node );
        ASSERT_TRUE( 2 == read.m_generated.size() );
        ASSERT_TRUE( read.m_autoScreenSize && read.m_nanite );
        ASSERT_TRUE( "Foliage" == read.m_sourceGroup );
        ASSERT_TRUE( 0 == read.m_levels.size() && 2 == read.GetSourceLevelCount() );
        ASSERT_TRUE( 1 == read.m_generated[ 0 ].lodIndex && 0 == read.m_generated[ 0 ].baseLevel && 0.5f == read.m_generated[ 0 ].percentTriangles && 0.75f == read.m_generated[ 0 ].percentVertices );
        ASSERT_TRUE( 10.0f == read.m_generated[ 0 ].pixelError && "any" == read.m_generated[ 0 ].criterion && 0.4f == read.m_generated[ 0 ].screenRelativeHeight );
        ASSERT_TRUE( 2 == read.m_generated[ 1 ].lodIndex && 1 == read.m_generated[ 1 ].baseLevel && 2.5f == read.m_generated[ 1 ].maxDeviation && read.m_generated[ 1 ].screenRelativeHeight < 0.0f );
        ASSERT_TRUE( "PercentTriangles" == read.m_extras.GetAttributeValueOrChildValueByName( "FallbackTarget" ).AsString() );
        CAssetLodGroup plain;
        CORE::CDataNode plainNode;
        authored.SerializeSettings( plainNode );
        ASSERT_TRUE( plainNode.IsEmpty() && !authored.HasGeneration() );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        GUCEF::vector< CAssetLodGroup > groups;
        ASSERT_TRUE( CConversionSidecar::ReadLodGroups( parsed, scene, groups ) );
        ASSERT_TRUE( 2 == groups.size() );
        if ( 2 == groups.size() )
        {
            ASSERT_TRUE( ball == groups[ 0 ].m_levels[ 0 ].node && 1 == groups[ 0 ].m_levels.size() && 2 == groups[ 0 ].m_generated.size() && groups[ 0 ].m_nanite && groups[ 0 ].m_autoScreenSize );
            ASSERT_TRUE( 2.5f == groups[ 0 ].m_generated[ 1 ].maxDeviation && "triangles" == groups[ 0 ].m_generated[ 1 ].criterion && 0.25f == groups[ 0 ].m_generated[ 1 ].percentTriangles );
            ASSERT_TRUE( 2 == groups[ 1 ].m_levels.size() && high == groups[ 1 ].m_levels[ 0 ].node && low == groups[ 1 ].m_levels[ 1 ].node && !groups[ 1 ].HasGeneration() );
        }

        // the root of a mesh asset has the name of the node that shows the mesh: the level is the node with the mesh, with and without the index
        CAssetScene twins;
        const UInt32 holder = twins.AddNode( "Prop" );
        const UInt32 shown = twins.AddNode( "Prop", (Int32) holder );
        twins.m_meshes.push_back( CAssetMesh() );
        twins.m_nodes[ shown ].mesh = 0;
        CAssetLodGroup ofTwins( generated );
        ofTwins.m_levels.clear();
        ofTwins.AddLevel( shown, -1.0f );
        twins.m_lodGroups.push_back( ofTwins );
        CORE::CDataNode twinSidecar;
        CConversionSidecar::Build( twins, entry, CORE::CString::StringVector(), "licence", context, "intermediate", twinSidecar );
        CORE::CString text = CCanonicalJson::ToJson( twinSidecar );
        ASSERT_TRUE( text.HasSubstr( "\"nodeIndex\"" ) > 0 );
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            CORE::CDataNode twinsParsed;
            ASSERT_TRUE( CCanonicalJson::Parse( text, twinsParsed ) && CConversionSidecar::ReadLodGroups( twinsParsed, twins, groups ) );
            ASSERT_TRUE( 1 == groups.size() && 1 == groups[ 0 ].m_levels.size() && shown == groups[ 0 ].m_levels[ 0 ].node && 2 == groups[ 0 ].m_generated.size() );
            text = text.ReplaceSubstr( "\"nodeIndex\"", "\"otherIndex\"" );
        }
        ASSERT_TRUE( "auto" == CCookSettings().m_lodPolicy && "auto" == CAssetPackManifest().GetLodPolicy() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneClone: a holder with two LOD children, a LOD group, a collider and a light is copied as three new nodes and a new group" )
    try
    {
        CAssetScene scene;
        BuildHolderScene( scene );
        const size_t nodeCount = scene.m_nodes.size();
        UInt32 copy = 0;
        ASSERT_TRUE( scene.CloneSubtree( 2, 0, copy ) );
        ASSERT_TRUE( nodeCount + 4 == scene.m_nodes.size() && nodeCount == copy );

        // the copy of the holder is a new child of the root, its children follow in order
        ASSERT_TRUE( "Holder" == scene.m_nodes[ copy ].name && 0 == scene.m_nodes[ copy ].parent && 3 == scene.m_nodes[ 0 ].children.size() && copy == scene.m_nodes[ 0 ].children[ 2 ] );
        ASSERT_TRUE( 3 == scene.m_nodes[ copy ].children.size() );
        const UInt32 copyLod0 = scene.m_nodes[ copy ].children[ 0 ];
        const UInt32 copyLod1 = scene.m_nodes[ copy ].children[ 1 ];
        const UInt32 copyLamp = scene.m_nodes[ copy ].children[ 2 ];
        ASSERT_TRUE( "Lod0" == scene.m_nodes[ copyLod0 ].name && "Lod1" == scene.m_nodes[ copyLod1 ].name && "Lamp" == scene.m_nodes[ copyLamp ].name );
        ASSERT_TRUE( (Int32) copy == scene.m_nodes[ copyLod0 ].parent && (Int32) copy == scene.m_nodes[ copyLamp ].parent );
        ASSERT_TRUE( copyLod0 > copy && copyLod1 > copyLod0 && copyLamp > copyLod1 );

        // meshes and the light are shared, the transform is copied
        ASSERT_TRUE( 0 == scene.m_nodes[ copyLod0 ].mesh && 1 == scene.m_nodes[ copyLod1 ].mesh && 2 == scene.m_meshes.size() );
        ASSERT_TRUE( 0 == scene.m_nodes[ copyLamp ].light && 1 == scene.m_lights.size() );
        ASSERT_TRUE( Near( 2.0f, scene.m_nodes[ copyLamp ].transform.position.y ) && Near( 3.0f, scene.m_nodes[ copyLamp ].transform.position.z ) );

        // a new LOD group over the new LOD nodes
        ASSERT_TRUE( 2 == scene.m_lodGroups.size() );
        const Int32 newGroup = scene.m_nodes[ copyLod0 ].lodGroup;
        ASSERT_TRUE( 1 == newGroup && newGroup == scene.m_nodes[ copyLod1 ].lodGroup );
        ASSERT_TRUE( 2 == scene.m_lodGroups[ newGroup ].m_levels.size() );
        ASSERT_TRUE( copyLod0 == scene.m_lodGroups[ newGroup ].m_levels[ 0 ].node && copyLod1 == scene.m_lodGroups[ newGroup ].m_levels[ 1 ].node );
        ASSERT_TRUE( Near( 0.5f, scene.m_lodGroups[ newGroup ].m_levels[ 0 ].screenRelativeHeight ) && Near( 0.1f, scene.m_lodGroups[ newGroup ].m_levels[ 1 ].screenRelativeHeight ) );

        // collider and extras are copied
        ASSERT_TRUE( 1 == scene.m_nodes[ copy ].colliders.size() && COLLIDERSHAPE_BOX == scene.m_nodes[ copy ].colliders[ 0 ].shape && Near( 3.0f, scene.m_nodes[ copy ].colliders[ 0 ].halfExtents[ 2 ] ) );
        ASSERT_TRUE( "Holder_C_1" == scene.m_nodes[ copy ].extras.GetAttributeValueOrChildValueByName( "unrealName" ).AsString() );

        // the source subtree is unchanged
        ASSERT_TRUE( 3 == scene.m_nodes[ 2 ].children.size() && 3 == scene.m_nodes[ 2 ].children[ 0 ] && 0 == scene.m_nodes[ 3 ].lodGroup );
        ASSERT_TRUE( 3 == scene.m_lodGroups[ 0 ].m_levels[ 0 ].node && 4 == scene.m_lodGroups[ 0 ].m_levels[ 1 ].node );
        ASSERT_TRUE( 1 == scene.m_nodes[ 2 ].colliders.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneClone: cloning under -1 adds a root node, a subtree with a skin is refused and leaves the scene unchanged" )
    try
    {
        CAssetScene scene;
        BuildHolderScene( scene );
        UInt32 copy = 0;
        ASSERT_TRUE( scene.CloneSubtree( 2, -1, copy ) );
        ASSERT_TRUE( 2 == scene.m_rootNodes.size() );
        ASSERT_TRUE( scene.m_rootNodes.back() == copy && -1 == scene.m_nodes[ copy ].parent );

        CAssetScene skinned;
        BuildHolderScene( skinned );
        skinned.m_skins.push_back( CAssetSkin() );
        skinned.m_nodes[ 4 ].skin = 0;
        const size_t nodeCount = skinned.m_nodes.size();
        const size_t rootCount = skinned.m_rootNodes.size();
        const size_t childCount = skinned.m_nodes[ 0 ].children.size();
        copy = 77;
        ASSERT_FALSE( skinned.CloneSubtree( 2, 0, copy ) );
        ASSERT_TRUE( 77 == copy && nodeCount == skinned.m_nodes.size() && rootCount == skinned.m_rootNodes.size() );
        ASSERT_TRUE( childCount == skinned.m_nodes[ 0 ].children.size() && 1 == skinned.m_lodGroups.size() );

        // a node or a parent that does not exist is refused too
        ASSERT_FALSE( scene.CloneSubtree( 99, 0, copy ) );
        ASSERT_FALSE( scene.CloneSubtree( 2, 99, copy ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SceneClone: SetParent moves a root node under another node and back to the root" )
    try
    {
        CAssetScene scene;
        const UInt32 a = scene.AddNode( "A" );
        const UInt32 b = scene.AddNode( "B" );
        const UInt32 c = scene.AddNode( "C", a );
        ASSERT_TRUE( 2 == scene.m_rootNodes.size() );

        scene.SetParent( b, (Int32) a );
        ASSERT_TRUE( 1 == scene.m_rootNodes.size() && a == scene.m_rootNodes[ 0 ] );
        ASSERT_TRUE( (Int32) a == scene.m_nodes[ b ].parent && 2 == scene.m_nodes[ a ].children.size() );
        ASSERT_TRUE( c == scene.m_nodes[ a ].children[ 0 ] && b == scene.m_nodes[ a ].children[ 1 ] );

        scene.SetParent( c, (Int32) b );
        ASSERT_TRUE( 1 == scene.m_nodes[ a ].children.size() && b == scene.m_nodes[ a ].children[ 0 ] );
        ASSERT_TRUE( 1 == scene.m_nodes[ b ].children.size() && c == scene.m_nodes[ b ].children[ 0 ] && (Int32) b == scene.m_nodes[ c ].parent );

        scene.SetParent( b, -1 );
        ASSERT_TRUE( 2 == scene.m_rootNodes.size() && b == scene.m_rootNodes[ 1 ] && -1 == scene.m_nodes[ b ].parent );
        ASSERT_TRUE( scene.m_nodes[ a ].children.empty() );
        ASSERT_TRUE( scene.IsInSubtree( c, b ) );

        // under a node of its own subtree, or a node that does not exist: unchanged
        scene.SetParent( b, (Int32) c );
        ASSERT_TRUE( -1 == scene.m_nodes[ b ].parent && 2 == scene.m_rootNodes.size() );
        scene.SetParent( b, 99 );
        ASSERT_TRUE( -1 == scene.m_nodes[ b ].parent && 2 == scene.m_rootNodes.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
