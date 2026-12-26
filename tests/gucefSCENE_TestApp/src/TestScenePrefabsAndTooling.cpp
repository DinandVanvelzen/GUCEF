/*
 *  gucefSCENE_TestApp: GUCEF test application for gucefSCENE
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
#include <stdlib.h>
#include <stddef.h>
#include <new>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_SCENE_H
#include "gucefSCENE.h"
#define GUCEF_SCENE_H
#endif /* GUCEF_SCENE_H ? */

#include "TestScenePrefabsAndTooling.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::SCENE;

// GUCEF_STRUCT_JUSTIFIED: test component holding an SEntityId link field for prefab remap verification
struct STestLinkComponent
{
    SEntityId target;
    Float32 weight;

    STestLinkComponent( void ) : target( SEntityId::Invalid() ), weight( 1.0f ) {}
};

static void
RegisterTestLinkComponent( CComponentRegistry& reg )
{
    if ( reg.IsRegistered( CComponentRegistry::ComputeTypeId( "TestLink" ) ) )
        return;

    SComponentTypeDesc desc;
    desc.name = "TestLink";
    desc.typeId = CComponentRegistry::ComputeTypeId( "TestLink" );
    desc.byteSize = static_cast< UInt32 >( sizeof( STestLinkComponent ) );
    desc.storageKind = COMPONENTSTORAGE_SPARSE_POOL;
    desc.flags = COMPONENTFLAG_SERIALIZABLE;

    SComponentFieldDesc fTarget;
    fTarget.name = "target";
    fTarget.fieldType = SCENEFIELD_ENTITY_REF;
    fTarget.byteOffset = static_cast< UInt32 >( offsetof( STestLinkComponent, target ) );
    fTarget.byteSize = static_cast< UInt32 >( sizeof( SEntityId ) );
    desc.fields.push_back( fTarget );

    SComponentFieldDesc fWeight;
    fWeight.name = "weight";
    fWeight.fieldType = SCENEFIELD_FLOAT32;
    fWeight.byteOffset = static_cast< UInt32 >( offsetof( STestLinkComponent, weight ) );
    fWeight.byteSize = static_cast< UInt32 >( sizeof( Float32 ) );
    desc.fields.push_back( fWeight );

    reg.RegisterType( desc );
}

template < typename TCmd >
static TCmd*
AllocCmd( void* mem )
{
    return static_cast< TCmd* >( mem );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformScenePrefabsAndToolingTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefSCENE Prefabs & Tooling" );

    GUCEF_TESTFW_TESTCASE( "NestedPrefabsOverridePatchesAndLinkRemapping" )
    {
        CSceneWorld world;
        RegisterTestLinkComponent( world.GetComponentRegistry() );

        /* Inner prefab: turret (slot 0 = pivot, slot 1 = barrel) */
        CPrefabDefinition turret( "prefab://turret", 1U );
        SPrefabSlotDef pivot;
        pivot.slotId = 0U;
        pivot.name = "TurretPivot";
        pivot.localPos[ 1 ] = 2.0;
        turret.AddSlot( pivot );

        SPrefabSlotDef barrel;
        barrel.slotId = 1U;
        barrel.parentSlotId = 0U;
        barrel.name = "Barrel";
        barrel.localPos[ 2 ] = 1.5;
        turret.AddSlot( barrel );

        /* Outer prefab: tank with nested turret + cross-entity TestLink from hull (0) -> turret pivot (100) */
        CPrefabDefinition tank( "prefab://tank", 1U );
        SPrefabSlotDef hull;
        hull.slotId = 0U;
        hull.name = "Hull";
        SPrefabComponentEntry linkComp;
        linkComp.typeName = "TestLink";
        hull.components.push_back( linkComp );
        SPrefabLinkEntry link;
        link.sourceComponentType = "TestLink";
        link.sourceFieldName = "target";
        link.targetSlotId = 100U;
        hull.links.push_back( link );
        tank.AddSlot( hull );

        SNestedPrefabRef nested;
        nested.anchorSlotId = 100U;
        nested.parentSlotId = 0U;
        nested.nestedPrefabId = "prefab://turret";
        nested.offsetPos[ 0 ] = 0.0;
        nested.offsetPos[ 1 ] = 1.0;
        nested.offsetPos[ 2 ] = 0.0;
        tank.AddNestedPrefab( nested );

        CPrefabLibrary lib;
        lib.RegisterPrefab( turret );
        lib.RegisterPrefab( tank );

        /* Override patch: change TestLink.weight + one deliberately orphaned slotId=9999 */
        CPrefabOverridePatch patch;
        SPrefabOverrideRecord ov1;
        ov1.op = PREFABOP_SET_FIELD;
        ov1.targetSlotId = 0U;
        ov1.componentType = "TestLink";
        ov1.fieldName = "weight";
        ov1.valueNode.SetValue( CORE::CVariant( 2.5f ) );
        patch.AddRecord( ov1 );

        SPrefabOverrideRecord ovOrphan;
        ovOrphan.op = PREFABOP_SET_FIELD;
        ovOrphan.targetSlotId = 9999U;
        ovOrphan.componentType = "TestLink";
        ovOrphan.fieldName = "weight";
        patch.AddRecord( ovOrphan );

        SEntityId root = SEntityId::Invalid();
        GUCEF::vector< SSlotToEntityMapping > slotMap;
        GUCEF::vector< SOrphanedOverrideRecord > orphans;
        GUCEF_TESTFW_ASSERT_TRUE( CPrefabInstantiator::Instantiate( world, lib, "prefab://tank", &patch, root, slotMap, orphans ) == SCENERESULT_SUCCESS );
        GUCEF_TESTFW_ASSERT_TRUE( root.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( slotMap.size() == 3U );
        GUCEF_TESTFW_ASSERT_TRUE( orphans.size() == 1U );
        GUCEF_TESTFW_ASSERT_TRUE( orphans[ 0 ].targetSlotId == 9999U );

        const STestLinkComponent* tl = world.GetComponent< STestLinkComponent >( root, "TestLink" );
        GUCEF_TESTFW_ASSERT_TRUE( tl != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( tl->target.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( world.IsAlive( tl->target ) );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetComponent< SNameTagComponent >( tl->target, "NameTag" )->name == "TurretPivot" );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( tl->weight - 2.5f ) < 1e-5f );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataNodeAndBinarySnapshotSerializationRoundTrip" )
    {
        CSceneWorld src;
        const SEntityId p = src.CreateEntity();
        const SEntityId c = src.CreateEntity();
        src.ActivateEntity( p );
        src.ActivateEntity( c );
        src.SetParent( c, p );
        src.SetLocalPosition( p, CSceneWorld::TPos3( 123.5, -42.25, 999.0 ) );
        src.SetLocalPosition( c, CSceneWorld::TPos3( 1.0, 2.0, 3.0 ) );
        src.AddOrGetComponent< SNameTagComponent >( p, "NameTag" )->name = "MotherShip";
        src.AddOrGetComponent< SNameTagComponent >( c, "NameTag" )->name = "Shuttle";
        src.AddOrGetComponent< SVelocityComponent >( c, "Velocity" )->linear[ 1 ] = 7.5f;
        src.PropagateTransforms();

        /* CDataNode round-trip */
        CORE::CDataNode dom;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::SaveWorldToDataNode( src, dom ) );
        CSceneWorld dstDom;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::LoadWorldFromDataNode( dstDom, dom ) );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetAliveEntityCount() == 2U );
        const SEntityId pDom = dstDom.FindEntityByGuid( src.GetEntityGuid( p ) );
        const SEntityId cDom = dstDom.FindEntityByGuid( src.GetEntityGuid( c ) );
        GUCEF_TESTFW_ASSERT_TRUE( pDom.IsValid() && cDom.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetParent( cDom ) == pDom );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetComponent< SNameTagComponent >( pDom, "NameTag" )->name == "MotherShip" );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( dstDom.GetTransforms().GetTransform( cDom.index ).worldPos.x - 124.5 ) < 1e-5 );

        /* Binary snapshot round-trip */
        CORE::CDynamicBuffer bin;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::SaveWorldToBinary( src, bin ) );
        GUCEF_TESTFW_ASSERT_TRUE( bin.GetDataSize() > 0U );
        CSceneWorld dstBin;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::LoadWorldFromBinary( dstBin, bin ) );
        GUCEF_TESTFW_ASSERT_TRUE( dstBin.GetAliveEntityCount() == 2U );
        const SEntityId cBin = dstBin.FindEntityByGuid( src.GetEntityGuid( c ) );
        GUCEF_TESTFW_ASSERT_TRUE( cBin.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( dstBin.GetComponent< SNameTagComponent >( cBin, "NameTag" )->name == "Shuttle" );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( dstBin.GetComponent< SVelocityComponent >( cBin, "Velocity" )->linear[ 1 ] - 7.5f ) < 1e-5f );
        GUCEF_TESTFW_ASSERT_TRUE( src.ComputeStateHash() == dstBin.ComputeStateHash() );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EditorUndoRedoCommandStackAndMerging" )
    {
        CSceneWorld world;
        CSceneUndoRedoStack stack( 32U );

        const SEntityGuid g = SEntityGuid::GenerateFromSeed( 4242ULL );
        CCreateEntityEditCommand* createCmd = new ( malloc( sizeof( CCreateEntityEditCommand ) ) ) CCreateEntityEditCommand( g, "Box" );
        GUCEF_TESTFW_ASSERT_TRUE( stack.ExecuteAndPush( world, createCmd ) );
        GUCEF_TESTFW_ASSERT_TRUE( world.FindEntityByGuid( g ).IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( stack.GetUndoCount() == 1U );

        /* Two consecutive transform drags on the same entity merge into 1 history entry */
        CSetTransformEditCommand* move1 = new ( malloc( sizeof( CSetTransformEditCommand ) ) )
            CSetTransformEditCommand( g, CSceneWorld::TPos3( 1.0, 0.0, 0.0 ), CSceneWorld::TQuat::Identity(), CSceneWorld::TVec3( 1.0f, 1.0f, 1.0f ) );
        CSetTransformEditCommand* move2 = new ( malloc( sizeof( CSetTransformEditCommand ) ) )
            CSetTransformEditCommand( g, CSceneWorld::TPos3( 5.0, 0.0, 0.0 ), CSceneWorld::TQuat::Identity(), CSceneWorld::TVec3( 1.0f, 1.0f, 1.0f ) );
        GUCEF_TESTFW_ASSERT_TRUE( stack.ExecuteAndPush( world, move1, true ) );
        GUCEF_TESTFW_ASSERT_TRUE( stack.ExecuteAndPush( world, move2, true ) );
        GUCEF_TESTFW_ASSERT_TRUE( stack.GetUndoCount() == 2U );

        const SEntityId id = world.FindEntityByGuid( g );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( world.GetTransforms().GetTransform( id.index ).localPos.x - 5.0 ) < 1e-5 );

        /* Undo merged move -> back to 0.0 */
        GUCEF_TESTFW_ASSERT_TRUE( stack.Undo( world ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( world.GetTransforms().GetTransform( id.index ).localPos.x - 0.0 ) < 1e-5 );

        /* Redo -> back to 5.0 */
        GUCEF_TESTFW_ASSERT_TRUE( stack.Redo( world ) );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( world.GetTransforms().GetTransform( id.index ).localPos.x - 5.0 ) < 1e-5 );

        /* Undo both -> entity gone */
        GUCEF_TESTFW_ASSERT_TRUE( stack.Undo( world ) );
        GUCEF_TESTFW_ASSERT_TRUE( stack.Undo( world ) );
        GUCEF_TESTFW_ASSERT_FALSE( world.FindEntityByGuid( g ).IsValid() );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PlayInEditorSnapshotCloneAndRestore" )
    {
        CSceneWorld world;
        const SEntityId hero = world.CreateEntity();
        world.ActivateEntity( hero );
        world.SetLocalPosition( hero, CSceneWorld::TPos3( 10.0, 20.0, 30.0 ) );
        world.AddOrGetComponent< SNameTagComponent >( hero, "NameTag" )->name = "Hero";
        world.PropagateTransforms();
        const UInt64 editorHash = world.ComputeStateHash();

        CScenePieController pie;
        GUCEF_TESTFW_ASSERT_TRUE( pie.EnterPlayMode( world ) );
        GUCEF_TESTFW_ASSERT_TRUE( pie.IsPlaying() );

        /* Mutate world destructively during play mode */
        world.SetLocalPosition( hero, CSceneWorld::TPos3( 999.0, 888.0, 777.0 ) );
        world.CreateEntity();
        world.CreateEntity();
        GUCEF_TESTFW_ASSERT_TRUE( world.GetAliveEntityCount() == 3U );
        GUCEF_TESTFW_ASSERT_TRUE( world.ComputeStateHash() != editorHash );

        /* Exit play mode restores exact editor state & hash */
        GUCEF_TESTFW_ASSERT_TRUE( pie.ExitPlayMode( world ) );
        GUCEF_TESTFW_ASSERT_FALSE( pie.IsPlaying() );
        GUCEF_TESTFW_ASSERT_TRUE( world.GetAliveEntityCount() == 1U );
        GUCEF_TESTFW_ASSERT_TRUE( world.ComputeStateHash() == editorHash );
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GupSceneFormatExtensionsComponentsAndRoundTrip" )
    {
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::IsGupSceneFileName( "levels/main.gupscene" ) );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::IsGupSceneFileName( "levels/main.gupscene.json" ) );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::IsGupSceneFileName( "LEVELS/MAIN.GUPSCENE.JSON" ) );
        GUCEF_TESTFW_ASSERT_FALSE( CSceneSerializer::IsGupSceneFileName( "levels/main.scene" ) );
        GUCEF_TESTFW_ASSERT_FALSE( CSceneSerializer::IsGupSceneFileName( "levels/main.scene.json" ) );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::IsGupSceneJsonFileName( "a.gupscene.json" ) );
        GUCEF_TESTFW_ASSERT_FALSE( CSceneSerializer::IsGupSceneJsonFileName( "a.gupscene" ) );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::StripSceneExtension( "dir/foo.gupscene.json" ) == "dir/foo" );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::StripSceneExtension( "dir/foo.gupscene" ) == "dir/foo" );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::StripSceneExtension( "dir/foo.scene.json" ) == "dir/foo" );
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::StripSceneExtension( "dir/foo.scene" ) == "dir/foo" );

        CSceneWorld src;
        src.SetWorldName( "TestGupScene" );
        src.SetTargetLine( "ogrenext" );
        src.SetSceneProperty( "sceneLook", "test.guplook.json", "str" );
        src.SetSceneProperty( "lightingUnits", "physical", "str" );

        const SEntityId root = src.CreateEntity();
        src.ActivateEntity( root );
        src.AddOrGetComponent< SNameTagComponent >( root, "NameTag" )->name = "RootMesh";
        src.SetLocalPosition( root, CSceneWorld::TPos3( 10.0, 2.5, -4.0 ) );
        {
            SRenderableRefComponent* rc = src.AddOrGetComponent< SRenderableRefComponent >( root, "RenderableRef" );
            rc->meshAsset.assetId = "meshes/crate.mesh";
            rc->meshAsset.revision = 3U;
            rc->renderingDistance = 150.0f;
            rc->castShadows = false;
            rc->isSkinned = true;
            rc->isStatic = true;
            rc->receivesDecals = false;
            rc->materialOverrides.push_back( "mat_wood" );
            rc->materialOverrides.push_back( "mat_iron" );
        }
        {
            SPropertyBagComponent* bag = src.AddOrGetComponent< SPropertyBagComponent >( root, "PropertyBag" );
            bag->SetProperty( "terrain", "ground.gupterrain.json", "str" );
            bag->SetProperty( "terrainOffsetX", "-12.5", "float" );
            bag->SetProperty( "particlePlayOnAwake", "true", "bool" );
        }

        const SEntityId lightEnt = src.CreateEntity();
        src.ActivateEntity( lightEnt );
        src.SetParent( lightEnt, root );
        src.AddOrGetComponent< SNameTagComponent >( lightEnt, "NameTag" )->name = "AreaLamp";
        {
            SLightComponent* lc = src.AddOrGetComponent< SLightComponent >( lightEnt, "Light" );
            lc->lightType = 3U;
            lc->color[ 0 ] = 0.9f; lc->color[ 1 ] = 0.7f; lc->color[ 2 ] = 0.4f;
            lc->intensity = 42.0f;
            lc->range = 80.0f;
            lc->innerAngleDeg = 15.0f;
            lc->outerAngleDeg = 55.0f;
            lc->attenuationConst = 0.01f;
            lc->attenuationLinear = 0.02f;
            lc->attenuationQuad = 0.5f;
            lc->rectSize[ 0 ] = 2.0f;
            lc->rectSize[ 1 ] = 1.5f;
            lc->castShadows = true;
            lc->lightProfile = "lamp.gupies.json";
        }

        const SEntityId camEnt = src.CreateEntity();
        src.ActivateEntity( camEnt );
        src.AddOrGetComponent< SNameTagComponent >( camEnt, "NameTag" )->name = "MainCam";
        {
            SCameraComponent* cc = src.AddOrGetComponent< SCameraComponent >( camEnt, "Camera" );
            cc->fovYDeg = 75.0f;
            cc->nearPlane = 0.25f;
            cc->farPlane = 2000.0f;
            cc->aspectRatio = 2.0f;
            cc->orthoWidth = 18.0f;
            cc->isOrthographic = true;
            cc->isPrimary = true;
        }
        src.PropagateTransforms();

        /* DataNode round-trip */
        CORE::CDataNode dom;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::SaveWorldToDataNode( src, dom ) );
        GUCEF_TESTFW_ASSERT_TRUE( dom.GetAttributeValue( "format" ).AsString() == "gupscene" );
        GUCEF_TESTFW_ASSERT_TRUE( dom.GetAttributeValue( "targetLine" ).AsString() == "ogrenext" );

        CSceneWorld dstDom;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::LoadWorldFromDataNode( dstDom, dom ) );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetWorldName() == "TestGupScene" );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetTargetLine() == "ogrenext" );
        CORE::CString lookVal;
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.TryGetSceneProperty( "sceneLook", lookVal ) && lookVal == "test.guplook.json" );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetAliveEntityCount() == 3U );

        const SEntityId rDom = dstDom.FindEntityByGuid( src.GetEntityGuid( root ) );
        const SEntityId lDom = dstDom.FindEntityByGuid( src.GetEntityGuid( lightEnt ) );
        const SEntityId cDom = dstDom.FindEntityByGuid( src.GetEntityGuid( camEnt ) );
        GUCEF_TESTFW_ASSERT_TRUE( rDom.IsValid() && lDom.IsValid() && cDom.IsValid() );
        GUCEF_TESTFW_ASSERT_TRUE( dstDom.GetParent( lDom ) == rDom );

        const SRenderableRefComponent* rcDom = dstDom.GetComponent< SRenderableRefComponent >( rDom, "RenderableRef" );
        GUCEF_TESTFW_ASSERT_TRUE( rcDom != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( rcDom->meshAsset.assetId == "meshes/crate.mesh" );
        GUCEF_TESTFW_ASSERT_TRUE( rcDom->meshAsset.revision == 3U );
        GUCEF_TESTFW_ASSERT_TRUE( rcDom->isSkinned && rcDom->isStatic && !rcDom->castShadows && !rcDom->receivesDecals );
        GUCEF_TESTFW_ASSERT_TRUE( rcDom->materialOverrides.size() == 2U && rcDom->materialOverrides[ 1 ] == "mat_iron" );

        const SPropertyBagComponent* bagDom = dstDom.GetComponent< SPropertyBagComponent >( rDom, "PropertyBag" );
        CORE::CString terrainVal;
        GUCEF_TESTFW_ASSERT_TRUE( bagDom != GUCEF_NULL && bagDom->TryGetProperty( "terrain", terrainVal ) && terrainVal == "ground.gupterrain.json" );

        const SLightComponent* lcDom = dstDom.GetComponent< SLightComponent >( lDom, "Light" );
        GUCEF_TESTFW_ASSERT_TRUE( lcDom != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( lcDom->lightType == 3U && lcDom->lightProfile == "lamp.gupies.json" );
        GUCEF_TESTFW_ASSERT_TRUE( fabs( lcDom->rectSize[ 0 ] - 2.0f ) < 1e-5f && fabs( lcDom->intensity - 42.0f ) < 1e-5f );

        const SCameraComponent* ccDom = dstDom.GetComponent< SCameraComponent >( cDom, "Camera" );
        GUCEF_TESTFW_ASSERT_TRUE( ccDom != GUCEF_NULL );
        GUCEF_TESTFW_ASSERT_TRUE( ccDom->isOrthographic && ccDom->isPrimary && fabs( ccDom->orthoWidth - 18.0f ) < 1e-5f );

        /* Binary V2 round-trip via LoadWorldFromGupSceneBuffer auto-detect */
        CORE::CDynamicBuffer bin;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::SaveWorldToBinary( src, bin ) );
        CSceneWorld dstBin;
        GUCEF_TESTFW_ASSERT_TRUE( CSceneSerializer::LoadWorldFromGupSceneBuffer( dstBin, bin, "test.gupscene" ) );
        GUCEF_TESTFW_ASSERT_TRUE( dstBin.GetTargetLine() == "ogrenext" );
        GUCEF_TESTFW_ASSERT_TRUE( src.ComputeStateHash() == dstBin.ComputeStateHash() );
        const SEntityId lBin = dstBin.FindEntityByGuid( src.GetEntityGuid( lightEnt ) );
        const SLightComponent* lcBin = dstBin.GetComponent< SLightComponent >( lBin, "Light" );
        GUCEF_TESTFW_ASSERT_TRUE( lcBin != GUCEF_NULL && lcBin->lightProfile == "lamp.gupies.json" && lcBin->lightType == 3U );
        const SEntityId rBin = dstBin.FindEntityByGuid( src.GetEntityGuid( root ) );
        const SRenderableRefComponent* rcBin = dstBin.GetComponent< SRenderableRefComponent >( rBin, "RenderableRef" );
        GUCEF_TESTFW_ASSERT_TRUE( rcBin != GUCEF_NULL && rcBin->materialOverrides.size() == 2U );
    }
    GUCEF_TESTFW_TESTCASE_END
}
