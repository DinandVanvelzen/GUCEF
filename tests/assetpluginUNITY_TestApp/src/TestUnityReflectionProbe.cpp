/*
 *  assetpluginUNITY_TestApp: Tests of the ReflectionProbe components of a Unity scene and the baked captures they use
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

#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityReflectionProbe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TText;

const char* const GuidScene = "f5000000000000000000000000000001";
const char* const GuidPrefab = "f5000000000000000000000000000002";
const char* const GuidLighting = "f5000000000000000000000000000003";
const char* const GuidCubeBase = "f50000000000000000000000000001";      /* + two digits: the cube of a baked probe */
const char* const GuidCustomCube = "f5000000000000000000000000000020";
const char* const PackagePath = "probes/probes.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/**
 *  A GameObject with its Transform and, when 'probe' is not empty, a ReflectionProbe component. The IDs are "<id>0" (the object),
 *  "<id>1" (the transform) and "<id>2" (the probe). 'father' is the ID of the parent as given to this function, 0 for none.
 */
TText
ProbeObject( UInt32 id, const char* name, UInt32 father, const char* position, const char* rotation, const char* scale, const TText& children, const TText& probe )
{
    const TText o = CORE::UInt32ToString( id );
    TText text = TText( "--- !u!1 &" ) + o + "0\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: " + o + "1}\n";
    if ( !probe.IsNULLOrEmpty() )
        text += TText( "  - component: {fileID: " ) + o + "2}\n";
    text += TText( "  m_Layer: 0\n  m_Name: " ) + name + "\n  m_IsActive: 1\n";
    text += TText( "--- !u!4 &" ) + o + "1\nTransform:\n  m_GameObject: {fileID: " + o + "0}\n  m_LocalRotation: " + rotation + "\n  m_LocalPosition: " + position +
            "\n  m_LocalScale: " + scale + "\n  m_Children:" + ( children.IsNULLOrEmpty() ? TText( " []\n" ) : TText( "\n" ) + children ) + "  m_Father: {fileID: " +
            ( 0 == father ? TText( "0" ) : CORE::UInt32ToString( father ) + "1" ) + "}\n";
    if ( !probe.IsNULLOrEmpty() )
        text += TText( "--- !u!215 &" ) + o + "2\nReflectionProbe:\n  m_ObjectHideFlags: 0\n  m_CorrespondingSourceObject: {fileID: 0}\n  m_PrefabInstance: {fileID: 0}\n  m_PrefabAsset: {fileID: 0}\n"
                "  m_GameObject: {fileID: " + o + "0}\n" + probe;
    return text;
}

/** The fields of a ReflectionProbe as the editor writes them (serializedVersion 2) */
TText
Probe( Int32 type, Int32 mode, const char* size, const char* offset, const char* blend, bool boxProjection, const char* intensity, Int32 importance, const TText& customTexture, bool enabled = true )
{
    return TText( "  m_Enabled: " ) + ( enabled ? "1" : "0" ) + "\n  serializedVersion: 2\n  m_Type: " + CORE::Int32ToString( type ) + "\n  m_Mode: " + CORE::Int32ToString( mode ) +
           "\n  m_RefreshMode: 0\n  m_TimeSlicingMode: 0\n  m_Resolution: 128\n  m_UpdateFrequency: 0\n  m_BoxSize: " + size + "\n  m_BoxOffset: " + offset +
           "\n  m_NearClip: 0.3\n  m_FarClip: 1000\n  m_ShadowDistance: 100\n  m_ClearFlags: 1\n  m_BackGroundColor: {r: 0.19215687, g: 0.3019608, b: 0.4745098, a: 0}\n"
           "  m_CullingMask:\n    serializedVersion: 2\n    m_Bits: 4294967295\n  m_IntensityMultiplier: " + intensity + "\n  m_BlendDistance: " + blend +
           "\n  m_HDR: 1\n  m_BoxProjection: " + ( boxProjection ? "1" : "0" ) + "\n  m_RenderDynamicObjects: 0\n  m_UseOcclusionCulling: 1\n  m_Importance: " + CORE::Int32ToString( importance ) +
           "\n  m_CustomBakedTexture: " + ( customTexture.IsNULLOrEmpty() ? TText( "{fileID: 0}" ) : customTexture ) + "\n";
}

TText
CubeGuid( UInt32 index )
{
    return TText( GuidCubeBase ) + ( index < 10 ? "0" : "" ) + CORE::UInt32ToString( index );
}

TText
CubeReference( UInt32 index )
{
    return TText( "{fileID: 8900000, guid: " ) + CubeGuid( index ) + ", type: 3}";
}

/** The scene: the probes and the hierarchies they sit in, and the lightmap settings that name the lighting data */
TText
SceneText( void )
{
    const char* const identity = "{x: 0, y: 0, z: 0, w: 1}";
    const char* const one = "{x: 1, y: 1, z: 1}";
    const char* const zero = "{x: 0, y: 0, z: 0}";
    TText text = YamlHeader;
    text += TText( "--- !u!157 &1\nLightmapSettings:\n  m_ObjectHideFlags: 0\n  serializedVersion: 12\n  m_LightingDataAsset: {fileID: 112000000, guid: " ) + GuidLighting + ", type: 2}\n";
    // 11: a baked box probe with all the fields; 12: a custom probe with a baked texture
    text += ProbeObject( 11, "BakedBox", 0, "{x: 1, y: 2, z: 3}", identity, one, "", Probe( 0, 0, "{x: 10, y: 4, z: 8}", "{x: 0, y: 1, z: 0}", "2", true, "1.5", 3, "" ) );
    text += ProbeObject( 12, "CustomWithTexture", 0, zero, identity, one, "", Probe( 0, 2, "{x: 6, y: 6, z: 6}", zero, "0.5", false, "1", 1, TText( "{fileID: 8900000, guid: " ) + GuidCustomCube + ", type: 3}" ) );
    // refused by name: realtime, a baked probe the lighting data has no capture for, a custom probe without a texture, a disabled component, the sphere type
    text += ProbeObject( 13, "Realtime", 0, zero, identity, one, "", Probe( 0, 1, "{x: 10, y: 10, z: 10}", zero, "1", false, "1", 1, "" ) );
    text += ProbeObject( 14, "BakedNoCapture", 0, zero, identity, one, "", Probe( 0, 0, "{x: 10, y: 10, z: 10}", zero, "1", false, "1", 1, "" ) );
    text += ProbeObject( 15, "CustomNoTexture", 0, zero, identity, one, "", Probe( 0, 2, "{x: 10, y: 10, z: 10}", zero, "0", false, "1", 1, "" ) );
    text += ProbeObject( 16, "Disabled", 0, zero, identity, one, "", Probe( 0, 0, "{x: 10, y: 10, z: 10}", zero, "1", false, "1", 1, "", false ) );
    text += ProbeObject( 17, "SphereType", 0, zero, identity, one, "", Probe( 1, 0, "{x: 10, y: 10, z: 10}", zero, "1", false, "1", 1, "" ) );
    // a probe under a parent that is rotated 90 degrees about y and scaled by 2: a child node undoes both
    text += ProbeObject( 18, "Group", 0, "{x: 5, y: 0, z: 0}", "{x: 0, y: 0.70710678, z: 0, w: 0.70710678}", "{x: 2, y: 2, z: 2}", "  - {fileID: 191}\n", "" );
    text += ProbeObject( 19, "InGroup", 18, "{x: 1, y: 0, z: 0}", identity, one, "", Probe( 0, 0, "{x: 4, y: 4, z: 4}", zero, "1", false, "1", 1, "" ) );
    // under a parent that is scaled by 2: a child node undoes the scale
    text += ProbeObject( 20, "Scaled", 0, zero, identity, "{x: 2, y: 2, z: 2}", "  - {fileID: 211}\n", "" );
    text += ProbeObject( 21, "InScaled", 20, zero, identity, one, "", Probe( 0, 0, "{x: 4, y: 4, z: 4}", zero, "1", false, "1", 1, "" ) );
    // a non-uniform scale above a rotation makes shear; a non-uniform scale together with a rotation cannot be undone by a node: refused by name
    text += ProbeObject( 22, "Squashed", 0, zero, identity, "{x: 2, y: 1, z: 1}", "  - {fileID: 231}\n", "" );
    text += ProbeObject( 23, "ShearProbe", 22, zero, "{x: 0, y: 0.38268343, z: 0, w: 0.92387953}", one, "", Probe( 0, 0, "{x: 4, y: 4, z: 4}", zero, "1", false, "1", 1, "" ) );
    text += ProbeObject( 24, "SquashedTurned", 0, zero, "{x: 0, y: 0.70710678, z: 0, w: 0.70710678}", "{x: 1, y: 2, z: 1}", "", Probe( 0, 0, "{x: 4, y: 4, z: 4}", zero, "1", false, "1", 1, "" ) );
    return text;
}

/** The lighting data: the cubes of the baked probes by the file ID of the component, and one for a component that is not in the scene */
TText
LightingText( void )
{
    const UInt32 probes[ 6 ] = { 112, 192, 212, 232, 242, 999 };
    TText text = YamlHeader;
    text += "--- !u!1120 &112000000\nLightingDataAsset:\n  m_Name: \n  m_Scene: {fileID: 0}\n  m_Lightmaps: []\n  m_LightmapsMode: 1\n  m_BakedReflectionProbeCubemaps:\n";
    for ( UInt32 p=0; p<6; ++p )
        text += TText( "  - " ) + CubeReference( p ) + "\n";
    text += "  m_BakedReflectionProbes:\n";
    for ( UInt32 p=0; p<6; ++p )
        text += TText( "  - targetObject: " ) + CORE::UInt32ToString( probes[ p ] ) + "\n    targetPrefab: 0\n";
    return text;
}

/** A prefab with a baked probe on the root and a custom probe with a texture on its child */
TText
PrefabText( void )
{
    const char* const identity = "{x: 0, y: 0, z: 0, w: 1}";
    const char* const one = "{x: 1, y: 1, z: 1}";
    const char* const zero = "{x: 0, y: 0, z: 0}";
    TText text = YamlHeader;
    text += ProbeObject( 31, "PrefabRoot", 0, zero, identity, one, "  - {fileID: 321}\n", Probe( 0, 0, "{x: 8, y: 8, z: 8}", zero, "1", false, "1", 1, "" ) );
    text += ProbeObject( 32, "PrefabCustom", 31, zero, identity, one, "", Probe( 0, 2, "{x: 2, y: 2, z: 2}", zero, "1", false, "1", 1, TText( "{fileID: 8900000, guid: " ) + GuidCustomCube + ", type: 3}" ) );
    return text;
}

bool
WriteProbePackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "f5000000000000000000000000000100" );
    project.AddText( "Assets/Scenes/Probes.unity", GuidScene, SceneText(), MakeMeta( GuidScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Prefabs/Probes.prefab", GuidPrefab, PrefabText(), MakeMeta( GuidPrefab, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Probes/LightingData.asset", GuidLighting, LightingText(), MakeMeta( GuidLighting, "NativeFormatImporter:\n  mainObjectFileID: 112000000\n  userData: \n" ) );
    for ( UInt32 p=0; p<6; ++p )
        project.AddText( TText( "Assets/Scenes/Probes/ReflectionProbe-" ) + CORE::UInt32ToString( p ) + ".exr", CubeGuid( p ), "exr", MakeMeta( CubeGuid( p ), "TextureImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Cubes/Custom.exr", GuidCustomCube, "exr", MakeMeta( GuidCustomCube, "TextureImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

bool
ImportAsset( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

/** The probe of the node with the name, GUCEF_NULL when none */
const CAssetReflectionProbe*
FindProbe( const CAssetScene& scene, const CORE::CString& nodeName )
{
    for ( size_t p=0; p<scene.bakedLighting.reflectionProbes.size(); ++p )
    {
        const Int32 node = scene.bakedLighting.reflectionProbes[ p ].node;
        if ( node >= 0 && (size_t) node < scene.nodes.size() && ( scene.nodes[ node ].name == nodeName || scene.nodes[ node ].name == nodeName + ".probe" ) )
            return &scene.bakedLighting.reflectionProbes[ p ];
    }
    return GUCEF_NULL;
}

/** The translation and the rotation and scale of the world matrix of a node */
bool
GetWorld( const CAssetScene& scene, Int32 node, MATH::TFloat32Transform3D& world )
{
    return MATH::TFloat32Transform3D::FromMatrix( scene.GetWorldMatrix( (UInt32) node ), world );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityReflectionProbeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.ReflectionProbe" );

    const bool written = WriteProbePackage();

    GUCEF_TESTFW_TESTCASE( "ReflectionProbe: a scene with probes makes the baked and custom probes with their box, blending and cube, and names what it leaves out" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "probes";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/probes/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Scenes/Probes.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        // kept: BakedBox, CustomWithTexture, InGroup, InScaled
        const CAssetBakedLighting& baked = scene.bakedLighting;
        ASSERT_TRUE( 4 == baked.reflectionProbes.size() && CORE::CString( "unity" ) == baked.source );
        CORE::CString validity;
        ASSERT_TRUE( baked.IsValid( validity, (UInt32) scene.nodes.size() ) );

        const CAssetReflectionProbe* box = FindProbe( scene, "BakedBox" );
        ASSERT_TRUE( GUCEF_NULL != box );
        ASSERT_TRUE( CAssetReflectionProbe::SHAPE_BOX == box->shape && Near( 10.0f, box->boxExtents[ 0 ] ) && Near( 4.0f, box->boxExtents[ 1 ] ) && Near( 8.0f, box->boxExtents[ 2 ] ) );
        ASSERT_TRUE( Near( 0.0f, box->boxOffset[ 0 ] ) && Near( 1.0f, box->boxOffset[ 1 ] ) && Near( 0.0f, box->boxOffset[ 2 ] ) );
        ASSERT_TRUE( Near( 2.0f, box->blendDistance ) && box->boxProjection && Near( 1.5f, box->intensity ) && 3 == box->priority );
        ASSERT_TRUE( CAssetReflectionProbe::MIPS_UNITY == box->mips && !box->prefiltered && box->cubeFile.HasSubstr( "ReflectionProbe-0.exr" ) >= 0 );
        ASSERT_TRUE( "BakedBox" == scene.nodes[ box->node ].name );     // a plain transform: the probe sits on the node of the component
        ASSERT_TRUE( Near( 0.0f, box->captureOffset[ 0 ] ) && Near( 0.0f, box->captureOffset[ 1 ] ) && Near( 0.0f, box->captureOffset[ 2 ] ) );

        const CAssetReflectionProbe* custom = FindProbe( scene, "CustomWithTexture" );
        ASSERT_TRUE( GUCEF_NULL != custom && custom->cubeFile.HasSubstr( "Custom.exr" ) >= 0 && Near( 0.5f, custom->blendDistance ) && !custom->boxProjection );

        // the rotation (90 degrees about y) and the scale (2) of the parent are undone by a child node: the world matrix of the node of the probe has no rotation and a scale of 1
        const CAssetReflectionProbe* group = FindProbe( scene, "InGroup" );
        ASSERT_TRUE( GUCEF_NULL != group && "InGroup.probe" == scene.nodes[ group->node ].name );
        MATH::TFloat32Transform3D world, parentWorld;
        ASSERT_TRUE( GetWorld( scene, group->node, world ) && GetWorld( scene, scene.nodes[ group->node ].parent, parentWorld ) );
        ASSERT_TRUE( Near( 1.0f, fabsf( world.rotation.w ) ) && Near( 0.0f, world.rotation.x ) && Near( 0.0f, world.rotation.y ) && Near( 0.0f, world.rotation.z ) );
        ASSERT_TRUE( Near( 1.0f, world.scale.x ) && Near( 1.0f, world.scale.y ) && Near( 1.0f, world.scale.z ) );
        ASSERT_TRUE( Near( parentWorld.position.x, world.position.x ) && Near( parentWorld.position.y, world.position.y ) && Near( parentWorld.position.z, world.position.z ) );
        ASSERT_TRUE( Near( 4.0f, group->boxExtents[ 0 ] ) );
        const CAssetReflectionProbe* scaled = FindProbe( scene, "InScaled" );
        ASSERT_TRUE( GUCEF_NULL != scaled && GetWorld( scene, scaled->node, world ) );
        ASSERT_TRUE( Near( 1.0f, world.scale.x ) && Near( 1.0f, world.scale.y ) && Near( 1.0f, world.scale.z ) && Near( 1.0f, fabsf( world.rotation.w ) ) );
        ASSERT_TRUE( 2 <= CountItems( report, REPORTITEM_APPROXIMATION, "have no effect in Unity" ) );

        // refused by name
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "Realtime" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "Realtime probe" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "BakedNoCapture" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "has no baked capture" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "CustomNoTexture" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "without a baked texture" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "Disabled" ) && 1 == CountItems( report, REPORTITEM_INFO, "component is disabled" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "SphereType" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "has the type 1" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "ShearProbe" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "has shear" ) );
        ASSERT_TRUE( GUCEF_NULL == FindProbe( scene, "SquashedTurned" ) && 1 == CountItems( report, REPORTITEM_SKIPPED, "rotation and a non-uniform scale" ) );

        // the lighting data names a cube for a component that is not in the scene: counted in what is not converted
        ASSERT_TRUE( 1 == baked.notConverted.GetAttributeValueOrChildValueByName( "bakedReflectionProbeCubemaps" ).AsUInt32( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReflectionProbe: a prefab asset keeps the custom probe with its texture and names the baked probe, whose capture belongs to a scene" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "probes";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/probes/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportAsset( context, importer, "Assets/Prefabs/Probes.prefab", scene, report ) );
        ASSERT_TRUE( 1 == scene.bakedLighting.reflectionProbes.size() && CORE::CString( "unity" ) == scene.bakedLighting.source );
        ASSERT_TRUE( GUCEF_NULL != FindProbe( scene, "PrefabCustom" ) && GUCEF_NULL == FindProbe( scene, "PrefabRoot" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_SKIPPED, "has no baked capture" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
