/*
 *  assetpluginUNITY_TestApp: Test application for the Unity importer plugin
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

#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityParticleReader.h"
#include "assetpluginUNITY_CUnityBuiltins.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityParticles.h"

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
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

namespace {

typedef CORE::CString TText;

const char* const GuidSparkMaterial = "a1000000000000000000000000000001";
const char* const GuidSparkPrefab = "a1000000000000000000000000000002";

/** A curve key at the indentation of a member of a module */
TText
Key( const TText& indent, const char* time, const char* value, const char* inSlope = "0", const char* outSlope = "0" )
{
    return indent + "- serializedVersion: 3\n" + indent + "  time: " + time + "\n" + indent + "  value: " + value + "\n" + indent + "  inSlope: " + inSlope + "\n" +
           indent + "  outSlope: " + outSlope + "\n" + indent + "  tangentMode: 0\n" + indent + "  weightedMode: 0\n";
}

/** A MinMaxCurve member: its state, scalars and the keys of the upper curve (the lower curve is flat at 0) */
TText
MinMaxCurve( const TText& indent, const char* name, int state, const char* scalar, const char* minScalar, const TText& maxKeys )
{
    const TText inner = indent + "  ";
    TText text = indent + name + ":\n" + inner + "serializedVersion: 2\n" + inner + "minMaxState: " + CORE::Int32ToString( state ) + "\n" +
                 inner + "scalar: " + scalar + "\n" + inner + "minScalar: " + minScalar + "\n";
    text += inner + "maxCurve:\n" + inner + "  serializedVersion: 2\n" + inner + "  m_Curve:\n" +
            ( maxKeys.IsNULLOrEmpty() ? Key( inner + "  ", "0", "1" ) + Key( inner + "  ", "1", "1" ) : maxKeys ) +
            inner + "  m_PreInfinity: 2\n" + inner + "  m_PostInfinity: 2\n" + inner + "  m_RotationOrder: 4\n";
    text += inner + "minCurve:\n" + inner + "  serializedVersion: 2\n" + inner + "  m_Curve:\n" + Key( inner + "  ", "0", "0" ) + Key( inner + "  ", "1", "0" ) +
            inner + "  m_PreInfinity: 2\n" + inner + "  m_PostInfinity: 2\n" + inner + "  m_RotationOrder: 4\n";
    return text;
}

/** A Gradient member: two colour keys and two alpha keys */
TText
GradientKeys( const TText& indent, const char* name, const char* first, const char* last, const char* lastTime )
{
    TText text = indent + name + ":\n" + indent + "  serializedVersion: 2\n" + indent + "  key0: " + first + "\n" + indent + "  key1: " + last + "\n";
    for ( int k=2; k<8; ++k )
        text += indent + "  key" + CORE::Int32ToString( k ) + ": {r: 0, g: 0, b: 0, a: 0}\n";
    text += indent + "  ctime0: 0\n" + indent + "  ctime1: " + lastTime + "\n" + indent + "  atime0: 0\n" + indent + "  atime1: " + lastTime + "\n";
    text += indent + "  m_Mode: 0\n" + indent + "  m_NumColorKeys: 2\n" + indent + "  m_NumAlphaKeys: 2\n";
    return text;
}

TText
GameObject( const char* id, const char* name, const char* transform, const char* system, const char* renderer )
{
    return "--- !u!1 &" + TText( id ) + "\nGameObject:\n  m_ObjectHideFlags: 0\n  m_CorrespondingSourceObject: {fileID: 0}\n  m_PrefabInstance: {fileID: 0}\n"
           "  m_PrefabAsset: {fileID: 0}\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: " + TText( transform ) + "}\n"
           "  - component: {fileID: " + TText( system ) + "}\n  - component: {fileID: " + TText( renderer ) + "}\n  m_Layer: 0\n  m_Name: " + TText( name ) + "\n  m_IsActive: 1\n";
}

TText
Transform( const char* id, const char* gameObject, const char* father, const TText& children )
{
    return "--- !u!4 &" + TText( id ) + "\nTransform:\n  m_ObjectHideFlags: 0\n  m_CorrespondingSourceObject: {fileID: 0}\n  m_PrefabInstance: {fileID: 0}\n"
           "  m_PrefabAsset: {fileID: 0}\n  m_GameObject: {fileID: " + TText( gameObject ) + "}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n"
           "  m_LocalPosition: {x: 0, y: 0, z: 0}\n  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children:" + ( children.IsNULLOrEmpty() ? TText( " []\n" ) : "\n" + children ) +
           "  m_Father: {fileID: " + TText( father ) + "}\n";
}

TText
Renderer( const char* id, const char* gameObject, int renderMode, int sortMode, const TText& material = "{fileID: 2100000, guid: " + TText( GuidSparkMaterial ) + ", type: 2}" )
{
    return "--- !u!199 &" + TText( id ) + "\nParticleSystemRenderer:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + TText( gameObject ) + "}\n"
           "  m_Enabled: 1\n  m_Materials:\n  - " + material + "\n  m_RenderMode: " + CORE::Int32ToString( renderMode ) + "\n"
           "  m_SortMode: " + CORE::Int32ToString( sortMode ) + "\n  m_LengthScale: 3\n  m_VelocityScale: 0.1\n  m_CameraVelocityScale: 0\n  m_RenderAlignment: 0\n"
           "  m_Pivot: {x: 0, y: 0.5, z: 0}\n  m_Flip: {x: 0, y: 0, z: 0}\n  m_Mesh: {fileID: 0}\n";
}

/** The rain (2022 layout: a cone, curves, a gradient, a sprite sheet, a sub-emitter on collision) and the splash (2017 layout of the bursts and the box) */
TText
SparkPrefab( void )
{
    const TText m = "    ";
    TText rain = "--- !u!198 &198000001\nParticleSystem:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 100001}\n  serializedVersion: 8\n"
                 "  lengthInSec: 4\n  simulationSpeed: 2\n  looping: 1\n  prewarm: 1\n  playOnAwake: 1\n  moveWithTransform: 1\n  scalingMode: 1\n";
    rain += MinMaxCurve( "  ", "startDelay", 0, "0", "0", "" );
    rain += "  InitialModule:\n    serializedVersion: 3\n    enabled: 1\n";
    rain += MinMaxCurve( m, "startLifetime", 3, "2", "1", "" );
    rain += MinMaxCurve( m, "startSpeed", 0, "5", "99", "" );
    rain += "    startColor:\n      serializedVersion: 2\n      minMaxState: 2\n      minColor: {r: 1, g: 0, b: 0, a: 1}\n      maxColor: {r: 0, g: 0, b: 1, a: 1}\n";
    rain += MinMaxCurve( m, "startSize", 3, "0.2", "0.1", "" );
    rain += MinMaxCurve( m, "startRotation", 3, "3.14159265", "0", "" );
    rain += "    maxNumParticles: 250\n    size3D: 0\n    rotation3D: 0\n";
    rain += MinMaxCurve( m, "gravityModifier", 0, "2", "0", "" );
    rain += "  ShapeModule:\n    serializedVersion: 6\n    enabled: 1\n    type: 4\n    angle: 20\n    length: 5\n    radiusThickness: 1\n"
            "    m_Position: {x: 0, y: 1, z: 0}\n    m_Rotation: {x: -90, y: 0, z: 0}\n    m_Scale: {x: 1, y: 1, z: 1}\n"
            "    radius:\n      value: 0.5\n      mode: 0\n    arc:\n      value: 360\n      mode: 0\n    randomDirectionAmount: 0\n    sphericalDirectionAmount: 0\n";
    rain += "  EmissionModule:\n    enabled: 1\n    serializedVersion: 4\n";
    rain += MinMaxCurve( m, "rateOverTime", 0, "40", "7", "" );
    rain += MinMaxCurve( m, "rateOverDistance", 0, "0", "0", "" );
    rain += "    m_BurstCount: 1\n    m_Bursts:\n    - serializedVersion: 2\n      time: 0\n" + MinMaxCurve( "      ", "countCurve", 0, "12", "12", "" ) +
            "      cycleCount: 0\n      repeatInterval: 0.5\n      probability: 1\n";
    rain += "  SizeModule:\n    enabled: 1\n" + MinMaxCurve( m, "curve", 1, "1", "1", Key( "        ", "0", "1", "-1", "-1" ) + Key( "        ", "1", "0", "-1", "-1" ) ) + "    separateAxes: 0\n";
    rain += "  RotationModule:\n    enabled: 1\n" + MinMaxCurve( m, "curve", 3, "1.5707963", "-1.5707963", "" ) + "    separateAxes: 0\n";
    rain += "  ColorModule:\n    enabled: 1\n    gradient:\n      serializedVersion: 2\n      minMaxState: 1\n" +
            GradientKeys( "      ", "maxGradient", "{r: 1, g: 1, b: 1, a: 1}", "{r: 1, g: 1, b: 1, a: 0}", "65535" );
    rain += "  UVModule:\n    enabled: 1\n    mode: 0\n    timeMode: 0\n    fps: 30\n    tilesX: 4\n    tilesY: 2\n    animationType: 0\n    rowIndex: 0\n"
            "    cycles: 2\n    rowMode: 0\n" + MinMaxCurve( m, "frameOverTime", 1, "0.9999", "0.9999", Key( "        ", "0", "0", "1", "1" ) + Key( "        ", "1", "1", "1", "1" ) ) +
            MinMaxCurve( m, "startFrame", 3, "0.9999", "0", "" );
    rain += "  VelocityModule:\n    enabled: 1\n" + MinMaxCurve( m, "x", 0, "0", "0", "" ) + MinMaxCurve( m, "y", 0, "1", "0", "" ) + MinMaxCurve( m, "z", 0, "0", "0", "" ) +
            MinMaxCurve( m, "orbitalX", 0, "0", "0", "" ) + MinMaxCurve( m, "orbitalY", 3, "1.5", "0.5", "" ) + MinMaxCurve( m, "orbitalZ", 0, "0", "0", "" ) +
            MinMaxCurve( m, "orbitalOffsetX", 0, "2", "0", "" ) + MinMaxCurve( m, "orbitalOffsetY", 0, "0", "0", "" ) + MinMaxCurve( m, "orbitalOffsetZ", 0, "0", "0", "" ) +
            MinMaxCurve( m, "radial", 0, "0.25", "0", "" ) + "    inWorldSpace: 1\n";
    rain += "  NoiseModule:\n    enabled: 1\n" + MinMaxCurve( m, "strength", 0, "0.5", "0.5", "" ) + "    frequency: 2\n    octaves: 1\n" + MinMaxCurve( m, "scrollSpeed", 0, "0", "0", "" );
    rain += "  CollisionModule:\n    enabled: 1\n    type: 1\n" + MinMaxCurve( m, "m_Bounce", 0, "0.5", "0", "" );
    rain += "  SubModule:\n    enabled: 1\n    subEmitters:\n    - serializedVersion: 3\n      emitter: {fileID: 198000002}\n      type: 1\n      properties: 0\n      emitProbability: 1\n";
    rain += "  LightsModule:\n    enabled: 1\n  TrailModule:\n    enabled: 0\n";

    TText splash = "--- !u!198 &198000002\nParticleSystem:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 100002}\n  serializedVersion: 5\n"
                   "  lengthInSec: 1\n  simulationSpeed: 1\n  looping: 0\n  prewarm: 0\n  playOnAwake: 1\n  moveWithTransform: 0\n";
    splash += "  InitialModule:\n    enabled: 1\n" + MinMaxCurve( m, "startLifetime", 0, "0.5", "0", "" ) + MinMaxCurve( m, "startSpeed", 0, "1", "0", "" ) +
              MinMaxCurve( m, "startSize", 0, "0.05", "0", "" ) + "    maxNumParticles: 20\n";
    splash += "  ShapeModule:\n    serializedVersion: 4\n    enabled: 1\n    type: 5\n    angle: 25\n    boxX: 2\n    boxY: 3\n    boxZ: 4\n    radius:\n      value: 1\n";
    splash += "  EmissionModule:\n    enabled: 1\n" + MinMaxCurve( m, "rateOverTime", 0, "0", "0", "" ) +
              "    m_BurstCount: 1\n    m_Bursts:\n    - time: 0\n      minCount: 4\n      maxCount: 8\n      cycleCount: 1\n      repeatInterval: 0.01\n";

    TText text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
    text += GameObject( "100001", "Rain", "400001", "198000001", "199000001" );
    text += Transform( "400001", "100001", "0", "  - {fileID: 400002}\n" );
    text += rain;
    text += Renderer( "199000001", "100001", 1, 1 );
    text += GameObject( "100002", "Splash", "400002", "198000002", "199000002" );
    text += Transform( "400002", "100002", "400001", "" );
    text += splash;
    text += Renderer( "199000002", "100002", 0, 0 );
    return text;
}

const char* const GuidFireMaterial = "a1000000000000000000000000000003";
const char* const GuidPipelinePrefab = "a1000000000000000000000000000004";

/** A system of the 2017 layout that emits a few particles */
TText
SmallSystem( const char* id, const char* gameObject )
{
    const TText m = "    ";
    return "--- !u!198 &" + TText( id ) + "\nParticleSystem:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + TText( gameObject ) + "}\n  serializedVersion: 5\n"
           "  lengthInSec: 1\n  simulationSpeed: 1\n  looping: 1\n  prewarm: 0\n  playOnAwake: 1\n  moveWithTransform: 0\n"
           "  InitialModule:\n    enabled: 1\n" + MinMaxCurve( m, "startLifetime", 0, "1", "0", "" ) + MinMaxCurve( m, "startSpeed", 0, "1", "0", "" ) +
           MinMaxCurve( m, "startSize", 0, "0.1", "0", "" ) + "    maxNumParticles: 20\n"
           "  EmissionModule:\n    enabled: 1\n" + MinMaxCurve( m, "rateOverTime", 0, "10", "0", "" );
}

/** Fire: a material of URP's Particles Unlit shader, which the package does not hold; Dots: Unity's built-in Default-Particle material */
TText
PipelinePrefab( void )
{
    TText text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
    text += GameObject( "100001", "Fire", "400001", "198000001", "199000001" );
    text += Transform( "400001", "100001", "0", "  - {fileID: 400002}\n" );
    text += SmallSystem( "198000001", "100001" );
    text += Renderer( "199000001", "100001", 0, 0, "{fileID: 2100000, guid: " + TText( GuidFireMaterial ) + ", type: 2}" );
    text += GameObject( "100002", "Dots", "400002", "198000002", "199000002" );
    text += Transform( "400002", "100002", "400001", "" );
    text += SmallSystem( "198000002", "100002" );
    text += Renderer( "199000002", "100002", 0, 0, "{fileID: 10301, guid: 0000000000000000f000000000000000, type: 0}" );
    return text;
}

const char* const GuidTrailPrefab = "a1000000000000000000000000000005";

/** Two systems that draw only their trails (render mode None): Streaks has a trail per particle, Ribbon one ribbon through its particles */
TText
TrailPrefab( void )
{
    const TText m = "    ";
    const TText trails = "  TrailModule:\n    enabled: 1\n" + MinMaxCurve( m, "lifetime", 0, "0.5", "0", "" ) + "    minVertexDistance: 0.3\n" +
                         MinMaxCurve( m, "widthOverTrail", 0, "0.25", "0", "" ) + "    colorOverTrail:\n      serializedVersion: 2\n      minMaxState: 0\n"
                         "      maxColor: {r: 1, g: 1, b: 1, a: 1}\n";
    const TText materials = "{fileID: 0}\n  - {fileID: 2100000, guid: " + TText( GuidSparkMaterial ) + ", type: 2}";
    TText text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
    text += GameObject( "100001", "Streaks", "400001", "198000001", "199000001" );
    text += Transform( "400001", "100001", "0", "  - {fileID: 400002}\n" );
    text += SmallSystem( "198000001", "100001" ) + trails + "    mode: 0\n";
    text += Renderer( "199000001", "100001", 5, 0, materials );
    text += GameObject( "100002", "Ribbon", "400002", "198000002", "199000002" );
    text += Transform( "400002", "100002", "400001", "" );
    text += SmallSystem( "198000002", "100002" ) + trails + "    mode: 1\n";
    text += Renderer( "199000002", "100002", 5, 0, materials );
    return text;
}

const char* const GuidMeshPrefab = "a1000000000000000000000000000011";

/** A system of mesh particles: a cube and a quad (built-in meshes, the quad weighs three times the cube), aligned to the velocity, with a start rotation about X of 90 degrees and a rotation over the lifetime about separate axes */
TText
MeshParticlePrefab( int renderMode )
{
    const TText m = "    ";
    TText system = "--- !u!198 &198000001\nParticleSystem:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 100001}\n  serializedVersion: 5\n"
                   "  lengthInSec: 1\n  simulationSpeed: 1\n  looping: 1\n  prewarm: 0\n  playOnAwake: 1\n  moveWithTransform: 0\n"
                   "  InitialModule:\n    enabled: 1\n    rotation3D: 1\n" + MinMaxCurve( m, "startLifetime", 0, "1", "0", "" ) + MinMaxCurve( m, "startSpeed", 0, "1", "0", "" ) +
                   MinMaxCurve( m, "startSize", 0, "0.5", "0", "" ) + MinMaxCurve( m, "startRotationX", 0, "1.5707964", "0", "" ) + "    maxNumParticles: 20\n"
                   "  EmissionModule:\n    enabled: 1\n" + MinMaxCurve( m, "rateOverTime", 0, "10", "0", "" );
    system += "  RotationModule:\n    enabled: 1\n" + MinMaxCurve( m, "curve", 0, "0.5", "0", "" ) + MinMaxCurve( m, "x", 0, "1", "0", "" ) + MinMaxCurve( m, "y", 0, "0", "0", "" ) +
              "    separateAxes: 1\n";
    const TText renderer = "--- !u!199 &199000001\nParticleSystemRenderer:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 100001}\n"
                           "  m_Enabled: 1\n  m_Materials:\n  - {fileID: 2100000, guid: " + TText( GuidSparkMaterial ) + ", type: 2}\n  m_RenderMode: " + CORE::Int32ToString( renderMode ) + "\n"
                           "  m_SortMode: 0\n  m_LengthScale: 3\n  m_VelocityScale: 0.1\n  m_CameraVelocityScale: 0\n  m_RenderAlignment: 4\n"
                           "  m_Pivot: {x: 0, y: 0, z: 0}\n  m_Flip: {x: 0, y: 0, z: 0}\n  m_MeshDistribution: 1\n"
                           "  m_Mesh: {fileID: 10202, guid: 0000000000000000e000000000000000, type: 0}\n"
                           "  m_Mesh1: {fileID: 10210, guid: 0000000000000000e000000000000000, type: 0}\n"
                           "  m_Mesh2: {fileID: 0}\n  m_Mesh3: {fileID: 0}\n  m_MeshWeighting: 1\n  m_MeshWeighting1: 3\n  m_MeshWeighting2: 1\n  m_MeshWeighting3: 1\n";
    TText text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
    text += GameObject( "100001", "Debris", "400001", "198000001", "199000001" );
    text += Transform( "400001", "100001", "0", "" );
    text += system + renderer;
    return text;
}

/** Imports the prefab of a project folder the way the pipeline does */
bool
ImportPrefab( const CORE::CString& folder, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    CAssetPackManifest manifest;
    manifest.id = "particles";
    manifest.source = folder;
    manifest.importer = "unity";
    manifest.intermediate = "/work/unityparticles/intermediate";
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    CUnityImporter importer;
    if ( !importer.IndexPack( context ) )
        return false;
    scene = CAssetScene();
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.SelectAsset( assetPath );
    return importer.CanImport( context.ToVfsPath( assetPath ), context ) && importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The guid of a material of the legacy built-in shader test: 06 and up */
TText
LegacyGuid( UInt32 index )
{
    static const char* const digits = "0123456789abcdef";
    TText guid = "a100000000000000000000000000000";
    guid += digits[ index & 15 ];
    return guid;
}

const char* const GuidLegacyPrefab = "a1000000000000000000000000000010";

/** A material of a built-in shader by file ID with the floats and colours given as YAML list entries */
TText
LegacyMaterial( const char* name, int shaderId, const TText& floats, const TText& colours )
{
    return "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_Name: " + TText( name ) + "\n"
           "  m_Shader: {fileID: " + CORE::Int32ToString( shaderId ) + ", guid: 0000000000000000f000000000000000, type: 0}\n  m_ShaderKeywords: \n  m_SavedProperties:\n"
           "    serializedVersion: 3\n    m_TexEnvs: []\n    m_Floats:\n" + floats + "    m_Colors:\n" + colours;
}

/** Seven systems, each with the legacy material of the same index (GUIDs from LegacyGuid( 6 )) */
TText
LegacyPrefab( void )
{
    static const char* const names[ 7 ] = { "Soft", "Birds", "Smoke", "Dark", "Minus", "Cut", "Odd" };
    TText children;
    for ( UInt32 n=1; n<7; ++n )
        children += "  - {fileID: " + CORE::UInt32ToString( 400001 + n ) + "}\n";
    TText text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
    for ( UInt32 n=0; n<7; ++n )
    {
        const TText object = CORE::UInt32ToString( 100001 + n );
        const TText transform = CORE::UInt32ToString( 400001 + n );
        const TText system = CORE::UInt32ToString( 198000001 + n );
        const TText renderer = CORE::UInt32ToString( 199000001 + n );
        text += GameObject( object.C_String(), names[ n ], transform.C_String(), system.C_String(), renderer.C_String() );
        text += 0 == n ? Transform( transform.C_String(), object.C_String(), "0", children ) : Transform( transform.C_String(), object.C_String(), "400001", "" );
        text += SmallSystem( system.C_String(), object.C_String() );
        text += Renderer( renderer.C_String(), object.C_String(), 0, 0, "{fileID: 2100000, guid: " + LegacyGuid( 6 + n ) + ", type: 2}" );
    }
    return text;
}

void
PerformUnityParticleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Particles" );

    GUCEF_TESTFW_TESTCASE( "Particles: MinMaxCurve and MinMaxGradient modes, Unity's Euler order of the shape rotation" )
    try
    {
        CORE::CDataNode curve( "curve", GUCEF_DATATYPE_OBJECT );
        curve.SetAttribute( "minMaxState", "3" );
        curve.SetAttribute( "scalar", "4" );
        curve.SetAttribute( "minScalar", "2" );
        bool weighted = false;
        const CAssetParticleCurve between = CUnityParticleReader::ReadCurve( &curve, 0.5f, weighted );
        ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCONSTANTS == between.mode && Near( 1.0f, between.GetMinimum() ) && Near( 2.0f, between.GetMaximum() ) );
        curve.SetAttribute( "minMaxState", "0" );
        ASSERT_TRUE( Near( 2.0f, CUnityParticleReader::ReadCurve( &curve, 0.5f, weighted ).GetAverage() ) );

        // Z, then X, then Y: (90, 90, 0) turns +Z to -X... checked against the product of the three rotations
        const Float32 euler[ 3 ] = { 0.0f, 90.0f, 0.0f };
        Float32 q[ 4 ];
        CUnityParticleReader::EulerToQuaternion( euler, q );
        ASSERT_TRUE( Near( 0.0f, q[ 0 ] ) && Near( 0.70710678f, q[ 1 ] ) && Near( 0.70710678f, q[ 3 ] ) );
        const Float32 both[ 3 ] = { 90.0f, 90.0f, 0.0f };
        CUnityParticleReader::EulerToQuaternion( both, q );
        ASSERT_TRUE( Near( 0.5f, q[ 0 ] ) && Near( 0.5f, q[ 1 ] ) && Near( -0.5f, q[ 2 ] ) && Near( 0.5f, q[ 3 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: a ParticleSystem with its renderer becomes a particle system of its GameObject: modules, the 2017 burst and box layout, a sub-emitter, the material's blending" )
    try
    {
        MakeWorkFolder( "unityparticles" );
        CTestUnityProject project;
        project.AddText( "Assets/Materials/Spark.mat", GuidSparkMaterial,
            "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_Name: Spark\n"
            "  m_Shader: {fileID: 200, guid: 0000000000000000f000000000000000, type: 0}\n  m_ShaderKeywords: \n  m_SavedProperties:\n    serializedVersion: 3\n"
            "    m_TexEnvs: []\n    m_Floats:\n    - _SrcBlend: 5\n    - _DstBlend: 1\n    m_Colors:\n    - _TintColor: {r: 0.5, g: 0.25, b: 0.5, a: 0.5}\n",
            MakeMeta( GuidSparkMaterial, "NativeFormatImporter:\n  mainObjectFileID: 2100000\n  userData: \n" ) );
        project.AddText( "Assets/Prefabs/Spark.prefab", GuidSparkPrefab, SparkPrefab(), MakeMeta( GuidSparkPrefab, "PrefabImporter:\n  userData: \n" ) );
        REQUIRE( project.WriteFolder( WorkDiskPath( "unityparticles/project" ) ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportPrefab( "/work/unityparticles/project", "Assets/Prefabs/Spark.prefab", scene, report ) );
        REQUIRE( 2 == scene.particleSystems.size() );
        const Int32 rainNode = FindNode( scene, "Rain" );
        REQUIRE( rainNode >= 0 && scene.nodes[ rainNode ].particleSystem >= 0 );
        const CAssetParticleSystem& rain = scene.particleSystems[ scene.nodes[ rainNode ].particleSystem ];
        ASSERT_TRUE( "Rain" == rain.name && Near( 4.0f, rain.duration ) && Near( 4.0f, rain.prewarm ) && Near( 2.0f, rain.simulationSpeed ) && 250 == rain.maxParticles );
        ASSERT_TRUE( PARTICLESPACE_WORLD == rain.simulationSpace );
        ASSERT_TRUE( Near( 1.0f, rain.startLifetime.GetMinimum() ) && Near( 2.0f, rain.startLifetime.GetMaximum() ) && Near( 5.0f, rain.startSpeed.GetAverage() ) );
        ASSERT_TRUE( Near( 180.0f, rain.startRotation.GetMaximum(), 1e-3f ) && Near( -19.62f, rain.gravity[ 1 ], 1e-3f ) );
        Float32 rgba[ 4 ];
        rain.startColour.Evaluate( 0.0f, 1.0f, rgba );
        ASSERT_TRUE( PARTICLECOLOUR_RANDOMBETWEENCOLOURS == rain.startColour.mode && Near( 1.0f, rgba[ 2 ] ) );
        ASSERT_TRUE( PARTICLESHAPE_CONE == rain.shape.type && Near( 20.0f, rain.shape.angle ) && Near( 0.5f, rain.shape.radius ) && Near( 1.0f, rain.shape.position[ 1 ] ) );
        Float32 axis[ 3 ];
        rain.shape.GetAxis( axis );
        ASSERT_TRUE( Near( 1.0f, axis[ 1 ], 1e-4f ) && PARTICLEDIRECTION_OUTWARD == rain.shape.directionMode );
        ASSERT_TRUE( Near( 40.0f, rain.rateOverTime.GetAverage() ) && 1 == rain.bursts.size() );
        if ( 1 == rain.bursts.size() )
            ASSERT_TRUE( 0 == rain.bursts[ 0 ].cycles && Near( 12.0f, rain.bursts[ 0 ].count.GetAverage() ) && Near( 0.5f, rain.bursts[ 0 ].interval ) );
        ASSERT_TRUE( rain.sizeOverLifetimeEnabled && Near( 0.5f, rain.sizeOverLifetime.Evaluate( 0.5f, 0.0f ) ) );
        ASSERT_TRUE( Near( -90.0f, rain.angularVelocity.GetMinimum(), 1e-3f ) && Near( 90.0f, rain.angularVelocity.GetMaximum(), 1e-3f ) );
        rain.colourOverLifetime.Evaluate( 0.5f, 0.0f, rgba );
        ASSERT_TRUE( rain.colourOverLifetimeEnabled && Near( 0.5f, rgba[ 3 ], 1e-3f ) );
        ASSERT_TRUE( rain.textureSheet.enabled && 4 == rain.textureSheet.tilesX && 2 == rain.textureSheet.tilesY && Near( 2.0f, rain.textureSheet.cycles ) && !rain.textureSheet.startFrame.IsConstant() );
        ASSERT_TRUE( rain.velocity.enabled && Near( 1.0f, rain.velocity.y.GetAverage() ) && PARTICLESPACE_WORLD == rain.velocity.space );
        ASSERT_TRUE( rain.orbitalVelocity.enabled && Near( 0.5f, rain.orbitalVelocity.y.GetMinimum() ) && Near( 1.5f, rain.orbitalVelocity.y.GetMaximum() ) && rain.orbitalVelocity.x.IsZero() );
        ASSERT_TRUE( Near( 2.0f, rain.orbitalOffset[ 0 ] ) && Near( 0.25f, rain.radialVelocity.GetAverage() ) && PARTICLESPACE_WORLD == rain.orbitalVelocity.space );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "orbital" ) && 0 == CountItems( report, REPORTITEM_SKIPPED, "radial" ) );
        ASSERT_TRUE( rain.noise.enabled && Near( 0.5f, rain.noise.strength.GetAverage() ) && Near( 2.0f, rain.noise.frequency ) );
        ASSERT_TRUE( rain.collision.enabled && rain.collision.world && Near( 0.5f, rain.collision.bounce ) );
        ASSERT_TRUE( PARTICLERENDER_STRETCHED == rain.renderer.mode && Near( 3.0f, rain.renderer.lengthScale ) && Near( 0.5f, rain.renderer.pivot[ 1 ] ) && PARTICLESORT_DISTANCE == rain.renderer.sortMode );
        ASSERT_TRUE( PARTICLEBLEND_ADDITIVE == rain.renderer.blendMode && Near( 1.0f, rain.renderer.tint[ 0 ] ) && Near( 0.5f, rain.renderer.tint[ 1 ] ) );
        ASSERT_TRUE( 1 == rain.subEmitters.size() );
        if ( 1 == rain.subEmitters.size() )
            ASSERT_TRUE( PARTICLETRIGGER_COLLISION == rain.subEmitters[ 0 ].trigger && rain.subEmitters[ 0 ].system >= 0 && "Splash" == scene.particleSystems[ rain.subEmitters[ 0 ].system ].name );
        ASSERT_TRUE( CountItems( report, REPORTITEM_SKIPPED, "LightsModule" ) > 0 );

        const Int32 splashNode = FindNode( scene, "Splash" );
        REQUIRE( splashNode >= 0 && scene.nodes[ splashNode ].particleSystem >= 0 );
        const CAssetParticleSystem& splash = scene.particleSystems[ scene.nodes[ splashNode ].particleSystem ];
        ASSERT_TRUE( !splash.looping && PARTICLESPACE_LOCAL == splash.simulationSpace && PARTICLESHAPE_BOX == splash.shape.type );
        // the box of the older layout in the canonical frame: X, Y (Unity's Z), Z (Unity's Y)
        ASSERT_TRUE( Near( 2.0f, splash.shape.boxSize[ 0 ] ) && Near( 4.0f, splash.shape.boxSize[ 1 ] ) && Near( 3.0f, splash.shape.boxSize[ 2 ] ) );
        ASSERT_TRUE( 1 == splash.bursts.size() && Near( 6.0f, splash.bursts[ 0 ].count.GetAverage() ) && 1 == splash.bursts[ 0 ].cycles );
        ASSERT_TRUE( CAssetParticleSystem::IsSubEmitter( scene.particleSystems, (UInt32) scene.nodes[ splashNode ].particleSystem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: the shaders and the default particle material of the render pipeline packages, which the packages do not hold, are known by their GUIDs" )
    try
    {
        MakeWorkFolder( "unitypipeline" );
        CTestUnityProject project;
        project.AddText( "Assets/Materials/Fire.mat", GuidFireMaterial,
            "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 8\n  m_Name: Fire\n"
            "  m_Shader: {fileID: 4800000, guid: 0406db5a14f94604a8c57ccfbc9f3b46, type: 3}\n  m_ValidKeywords:\n  - _SOFTPARTICLES_ON\n  - _SURFACE_TYPE_TRANSPARENT\n"
            "  m_SavedProperties:\n    serializedVersion: 3\n    m_TexEnvs: []\n    m_Floats:\n    - _Blend: 2\n    - _ColorMode: 1\n    - _Surface: 1\n"
            "    m_Colors:\n    - _BaseColor: {r: 1, g: 0.5, b: 0.25, a: 1}\n",
            MakeMeta( GuidFireMaterial, "NativeFormatImporter:\n  mainObjectFileID: 2100000\n  userData: \n" ) );
        project.AddText( "Assets/Prefabs/Pipeline.prefab", GuidPipelinePrefab, PipelinePrefab(), MakeMeta( GuidPipelinePrefab, "PrefabImporter:\n  userData: \n" ) );
        REQUIRE( project.WriteFolder( WorkDiskPath( "unitypipeline/project" ) ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportPrefab( "/work/unitypipeline/project", "Assets/Prefabs/Pipeline.prefab", scene, report ) );
        REQUIRE( 2 == scene.particleSystems.size() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_WARNING, "not in the package" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "does not say how it blends" ) );

        const Int32 fireNode = FindNode( scene, "Fire" );
        REQUIRE( fireNode >= 0 && scene.nodes[ fireNode ].particleSystem >= 0 );
        const CAssetParticleSystem& fire = scene.particleSystems[ scene.nodes[ fireNode ].particleSystem ];
        ASSERT_TRUE( PARTICLEBLEND_ADDITIVE == fire.renderer.blendMode && fire.renderer.softParticles && !fire.renderer.lit );
        REQUIRE( fire.renderer.material >= 0 );
        const CAssetMaterial& fireMaterial = scene.materials[ fire.renderer.material ];
        ASSERT_TRUE( "Universal Render Pipeline/Particles/Unlit" == fireMaterial.source.shaderName && fireMaterial.unlit && ALPHAMODE_BLEND == fireMaterial.alphaMode );
        ASSERT_TRUE( "urpParticlesUnlit" == fireMaterial.source.properties.GetAttributeValue( "shaderKind" ).AsString() );
        ASSERT_TRUE( Near( 0.5f, fire.renderer.tint[ 1 ] ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "by additive in the source" ) > 0 );

        const Int32 dotsNode = FindNode( scene, "Dots" );
        REQUIRE( dotsNode >= 0 && scene.nodes[ dotsNode ].particleSystem >= 0 );
        const CAssetParticleSystem& dots = scene.particleSystems[ scene.nodes[ dotsNode ].particleSystem ];
        ASSERT_TRUE( PARTICLEBLEND_ALPHA == dots.renderer.blendMode && !dots.renderer.lit && !dots.renderer.softParticles );
        REQUIRE( dots.renderer.material >= 0 );
        const CAssetMaterial& dotsMaterial = scene.materials[ dots.renderer.material ];
        ASSERT_TRUE( "Default-Particle" == dotsMaterial.name && dotsMaterial.unlit && ALPHAMODE_BLEND == dotsMaterial.alphaMode && !dotsMaterial.baseColorTexture.IsUsed() );
        ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "default particle material" ) > 0 );

        // Default-ParticleSystem of the built-in extra resources looks the same
        ASSERT_TRUE( CUnityBuiltins::IsDefaultParticleMaterial( "0000000000000000f000000000000000", 10308 ) );
        ASSERT_FALSE( CUnityBuiltins::IsDefaultParticleMaterial( "0000000000000000f000000000000000", 10303 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Particles: a system that draws only its trails keeps them with the trail material; ribbon trails become a ribbon through the particles" )
    try
    {
        MakeWorkFolder( "unitytrails" );
        CTestUnityProject project;
        project.AddText( "Assets/Materials/Spark.mat", GuidSparkMaterial,
            "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_Name: Spark\n"
            "  m_Shader: {fileID: 200, guid: 0000000000000000f000000000000000, type: 0}\n  m_ShaderKeywords: \n  m_SavedProperties:\n    serializedVersion: 3\n"
            "    m_TexEnvs: []\n    m_Floats:\n    - _SrcBlend: 5\n    - _DstBlend: 1\n    m_Colors:\n    - _TintColor: {r: 0.5, g: 0.5, b: 0.5, a: 0.5}\n",
            MakeMeta( GuidSparkMaterial, "NativeFormatImporter:\n  mainObjectFileID: 2100000\n  userData: \n" ) );
        project.AddText( "Assets/Prefabs/Trails.prefab", GuidTrailPrefab, TrailPrefab(), MakeMeta( GuidTrailPrefab, "PrefabImporter:\n  userData: \n" ) );
        REQUIRE( project.WriteFolder( WorkDiskPath( "unitytrails/project" ) ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportPrefab( "/work/unitytrails/project", "Assets/Prefabs/Trails.prefab", scene, report ) );
        REQUIRE( 2 == scene.particleSystems.size() );

        const Int32 streaksNode = FindNode( scene, "Streaks" );
        REQUIRE( streaksNode >= 0 && scene.nodes[ streaksNode ].particleSystem >= 0 );
        const CAssetParticleSystem& streaks = scene.particleSystems[ scene.nodes[ streaksNode ].particleSystem ];
        ASSERT_TRUE( PARTICLERENDER_NONE == streaks.renderer.mode && streaks.trails.enabled );
        ASSERT_TRUE( Near( 0.5f, streaks.trails.lifetime.GetAverage() ) && Near( 0.3f, streaks.trails.minVertexDistance ) && Near( 0.25f, streaks.trails.widthOverTrail.GetAverage() ) );
        ASSERT_TRUE( streaks.renderer.material >= 0 && streaks.renderer.material == streaks.renderer.trailMaterial );
        ASSERT_TRUE( PARTICLEBLEND_ADDITIVE == streaks.renderer.blendMode );

        const Int32 ribbonNode = FindNode( scene, "Ribbon" );
        REQUIRE( ribbonNode >= 0 && scene.nodes[ ribbonNode ].particleSystem >= 0 );
        const CAssetParticleSystem& ribbon = scene.particleSystems[ scene.nodes[ ribbonNode ].particleSystem ];
        ASSERT_TRUE( PARTICLERENDER_RIBBON == ribbon.renderer.mode && !ribbon.trails.enabled && ribbon.renderer.material >= 0 );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "ribbon through the particles" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Particles: render mode Mesh keeps the meshes m_Mesh to m_Mesh3 with their weights, the alignment to the velocity, the pivot, the start rotation about X and the rotation about separate axes; other render modes do not carry the 3D rotation" )
    try
    {
        MakeWorkFolder( "unitymeshparticles" );
        CTestUnityProject project;
        project.AddText( "Assets/Materials/Spark.mat", GuidSparkMaterial,
            "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_Name: Spark\n"
            "  m_Shader: {fileID: 200, guid: 0000000000000000f000000000000000, type: 0}\n  m_ShaderKeywords: \n  m_SavedProperties:\n    serializedVersion: 3\n"
            "    m_TexEnvs: []\n    m_Floats: []\n    m_Colors: []\n",
            MakeMeta( GuidSparkMaterial, "NativeFormatImporter:\n  mainObjectFileID: 2100000\n  userData: \n" ) );
        project.AddText( "Assets/Prefabs/Debris.prefab", GuidMeshPrefab, MeshParticlePrefab( 4 ), MakeMeta( GuidMeshPrefab, "PrefabImporter:\n  userData: \n" ) );
        project.AddText( "Assets/Prefabs/Flat.prefab", GuidLegacyPrefab, MeshParticlePrefab( 0 ), MakeMeta( GuidLegacyPrefab, "PrefabImporter:\n  userData: \n" ) );
        REQUIRE( project.WriteFolder( WorkDiskPath( "unitymeshparticles/project" ) ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportPrefab( "/work/unitymeshparticles/project", "Assets/Prefabs/Debris.prefab", scene, report ) );
        REQUIRE( 1 == scene.particleSystems.size() );
        const CAssetParticleSystem& debris = scene.particleSystems[ 0 ];
        ASSERT_TRUE( PARTICLERENDER_MESH == debris.renderer.mode );
        ASSERT_TRUE( 2 == debris.meshParticles.meshes.size() );
        if ( 2 == debris.meshParticles.meshes.size() )
        {
            const CAssetParticleSystem::SMeshEntry& cube = debris.meshParticles.meshes[ 0 ];
            const CAssetParticleSystem::SMeshEntry& quad = debris.meshParticles.meshes[ 1 ];
            ASSERT_TRUE( cube.mesh >= 0 && quad.mesh >= 0 && cube.mesh != quad.mesh );
            ASSERT_TRUE( cube.mesh == debris.renderer.mesh );
            ASSERT_TRUE( Near( 1.0f, cube.weight ) && Near( 3.0f, quad.weight ) );
            ASSERT_TRUE( cube.mesh < (Int32) scene.meshes.size() && quad.mesh < (Int32) scene.meshes.size() );
            // a mesh of the system draws with the material of the renderer
            ASSERT_TRUE( debris.renderer.material >= 0 && debris.meshParticles.overrideMaterials.size() == scene.meshes[ cube.mesh ].subMeshes.size() );
        }
        ASSERT_TRUE( PARTICLEMESHFACING_VELOCITY == debris.meshParticles.facing );
        // the start rotation about X: 90 degrees (Unity stores radians); the rotation over the lifetime about X is 1 radian per second, about Y none
        ASSERT_TRUE( debris.startRotation3D && Near( 90.0f, debris.startRotationX.GetAverage() ) );
        ASSERT_TRUE( debris.angularVelocity3D && Near( 57.29578f, debris.angularVelocityX.GetAverage() ) && Near( 0.0f, debris.angularVelocityY.GetAverage() ) && Near( 28.64789f, debris.angularVelocity.GetAverage() ) );
        // the facing is by Unity's mesh axes: +Z forward, +Y up
        ASSERT_TRUE( Near( 1.0f, debris.meshParticles.facingAxis[ 2 ] ) && Near( 1.0f, debris.meshParticles.upAxis[ 1 ] ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_APPROXIMATION, "about separate axes is its rotation about the view axis" ) );

        // the same system drawn as billboards has no axes of its own to rotate about
        CAssetScene flatScene;
        CConversionReport flatReport;
        REQUIRE( ImportPrefab( "/work/unitymeshparticles/project", "Assets/Prefabs/Flat.prefab", flatScene, flatReport ) );
        REQUIRE( 1 == flatScene.particleSystems.size() );
        ASSERT_TRUE( PARTICLERENDER_MESH != flatScene.particleSystems[ 0 ].renderer.mode && !flatScene.particleSystems[ 0 ].angularVelocity3D );
        ASSERT_TRUE( 1 == CountItems( flatReport, REPORTITEM_APPROXIMATION, "about separate axes is its rotation about the view axis" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Particles: the built-in legacy particle shaders by their table: blend, tint and lighting, whatever left-over properties the material holds" )
    try
    {
        MakeWorkFolder( "unitylegacy" );
        CTestUnityProject project;
        const TText meta = "NativeFormatImporter:\n  mainObjectFileID: 2100000\n  userData: \n";
        const TText grey = "{r: 0.25, g: 0.25, b: 0.25, a: 0.25}";
        project.AddText( "Assets/Materials/Soft.mat", LegacyGuid( 6 ), LegacyMaterial( "Soft", 202, "    - _SrcBlend: 1\n    - _DstBlend: 10\n    - _InvFade: 1\n",
                         "    - _TintColor: {r: 0.1, g: 0.1, b: 0.1, a: 0.1}\n    - _BaseColor: {r: 0.2, g: 0.2, b: 0.2, a: 1}\n" ), MakeMeta( LegacyGuid( 6 ), meta ) );
        project.AddText( "Assets/Materials/Birds.mat", LegacyGuid( 7 ), LegacyMaterial( "Birds", 203, "    - _SrcBlend: 1\n    - _DstBlend: 0\n",
                         "    - _BaseColor: {r: 1, g: 1, b: 1, a: 1}\n    - _TintColor: {r: 0.5, g: 0.25, b: 0.5, a: 0.5}\n" ), MakeMeta( LegacyGuid( 7 ), meta ) );
        project.AddText( "Assets/Materials/Smoke.mat", LegacyGuid( 8 ), LegacyMaterial( "Smoke", 208, "",
                         "    - _EmisColor: {r: 0.2, g: 0.2, b: 0.2, a: 0}\n    - _TintColor: {r: 0.25, g: 0.25, b: 0.25, a: 0.25}\n" ), MakeMeta( LegacyGuid( 8 ), meta ) );
        project.AddText( "Assets/Materials/Dark.mat", LegacyGuid( 9 ), LegacyMaterial( "Dark", 10723, "", "    - _TintColor: " + grey + "\n" ), MakeMeta( LegacyGuid( 9 ), meta ) );
        project.AddText( "Assets/Materials/Minus.mat", LegacyGuid( 10 ), LegacyMaterial( "Minus", 211, "    - _Mode: 5\n    - _SrcBlend: 5\n    - _DstBlend: 1\n",
                         "    - _Color: {r: 1, g: 0.5, b: 1, a: 1}\n" ), MakeMeta( LegacyGuid( 10 ), meta ) );
        project.AddText( "Assets/Materials/Cut.mat", LegacyGuid( 11 ), LegacyMaterial( "Cut", 211, "    - _Mode: 1\n    - _Cutoff: 0.4\n", "" ), MakeMeta( LegacyGuid( 11 ), meta ) );
        project.AddText( "Assets/Materials/Odd.mat", LegacyGuid( 12 ), LegacyMaterial( "Odd", 204, "    - _SrcBlend: 1\n    - _DstBlend: 0\n", "" ), MakeMeta( LegacyGuid( 12 ), meta ) );
        project.AddText( "Assets/Prefabs/Legacy.prefab", GuidLegacyPrefab, LegacyPrefab(), MakeMeta( GuidLegacyPrefab, "PrefabImporter:\n  userData: \n" ) );
        REQUIRE( project.WriteFolder( WorkDiskPath( "unitylegacy/project" ) ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportPrefab( "/work/unitylegacy/project", "Assets/Prefabs/Legacy.prefab", scene, report ) );
        REQUIRE( 7 == scene.particleSystems.size() );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "unknown built-in shader" ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "not named in the package" ) >= 1 );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "soft additive" ) >= 1 );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "fades the colour to white" ) >= 1 );

        const char* const names[ 7 ] = { "Soft", "Birds", "Smoke", "Dark", "Minus", "Cut", "Odd" };
        const CAssetParticleSystem* systems[ 7 ];
        const CAssetMaterial* materials[ 7 ];
        for ( UInt32 n=0; n<7; ++n )
        {
            const Int32 node = FindNode( scene, names[ n ] );
            REQUIRE( node >= 0 && scene.nodes[ node ].particleSystem >= 0 );
            systems[ n ] = &scene.particleSystems[ scene.nodes[ node ].particleSystem ];
            REQUIRE( systems[ n ]->renderer.material >= 0 );
            materials[ n ] = &scene.materials[ systems[ n ]->renderer.material ];
        }

        // Additive (Soft): its own blend, no tint property, whatever the left-over HDRP properties say
        ASSERT_TRUE( PARTICLEBLEND_SOFTADDITIVE == systems[ 0 ]->renderer.blendMode && !systems[ 0 ]->renderer.lit && !systems[ 0 ]->renderer.softParticles );
        ASSERT_TRUE( Near( 1.0f, systems[ 0 ]->renderer.tint[ 0 ] ) && Near( 1.0f, systems[ 0 ]->renderer.tint[ 3 ] ) );
        ASSERT_TRUE( "Legacy Shaders/Particles/Additive (Soft)" == materials[ 0 ]->source.shaderName && materials[ 0 ]->unlit && ALPHAMODE_BLEND == materials[ 0 ]->alphaMode && materials[ 0 ]->doubleSided );
        ASSERT_TRUE( Near( 1.0f, materials[ 0 ]->baseColorFactor[ 0 ] ) && Near( 1.0f, materials[ 0 ]->baseColorFactor[ 3 ] ) );
        ASSERT_TRUE( "builtinParticle" == materials[ 0 ]->source.properties.GetAttributeValue( "shaderKind" ).AsString() );

        // Alpha Blended: _TintColor doubled
        ASSERT_TRUE( PARTICLEBLEND_ALPHA == systems[ 1 ]->renderer.blendMode );
        ASSERT_TRUE( Near( 1.0f, systems[ 1 ]->renderer.tint[ 0 ] ) && Near( 0.5f, systems[ 1 ]->renderer.tint[ 1 ] ) && Near( 1.0f, systems[ 1 ]->renderer.tint[ 2 ] ) && Near( 1.0f, systems[ 1 ]->renderer.tint[ 3 ] ) );
        ASSERT_TRUE( Near( 1.0f, materials[ 1 ]->baseColorFactor[ 0 ] ) && Near( 0.2140f, materials[ 1 ]->baseColorFactor[ 1 ], 1e-3f ) && Near( 1.0f, materials[ 1 ]->baseColorFactor[ 3 ] ) );

        // VertexLit Blended: lit, the emission colour, no tint
        ASSERT_TRUE( PARTICLEBLEND_ALPHA == systems[ 2 ]->renderer.blendMode && systems[ 2 ]->renderer.lit );
        ASSERT_TRUE( Near( 1.0f, systems[ 2 ]->renderer.tint[ 0 ] ) && Near( 1.0f, systems[ 2 ]->renderer.tint[ 3 ] ) );
        ASSERT_TRUE( !materials[ 2 ]->unlit && Near( 0.0331f, materials[ 2 ]->emissiveFactor[ 0 ], 1e-3f ) );

        // Mobile Multiply
        ASSERT_TRUE( PARTICLEBLEND_MULTIPLY == systems[ 3 ]->renderer.blendMode && Near( 1.0f, systems[ 3 ]->renderer.tint[ 0 ] ) );

        // Particles/Standard Unlit: the blend from _Mode
        ASSERT_TRUE( PARTICLEBLEND_SUBTRACT == systems[ 4 ]->renderer.blendMode && Near( 1.0f, systems[ 4 ]->renderer.tint[ 0 ] ) && Near( 0.5f, systems[ 4 ]->renderer.tint[ 1 ] ) );
        ASSERT_TRUE( ALPHAMODE_BLEND == materials[ 4 ]->alphaMode );
        ASSERT_TRUE( PARTICLEBLEND_OPAQUE == systems[ 5 ]->renderer.blendMode && Near( 0.4f, systems[ 5 ]->renderer.alphaCutoff ) );
        ASSERT_TRUE( ALPHAMODE_MASK == materials[ 5 ]->alphaMode && Near( 0.4f, materials[ 5 ]->alphaCutoff ) );

        // an ID the table does not hold keeps the generic path
        ASSERT_TRUE( PARTICLEBLEND_ALPHA == systems[ 6 ]->renderer.blendMode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
