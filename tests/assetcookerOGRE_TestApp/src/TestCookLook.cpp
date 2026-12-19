/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the look of a scene: the .guplook file, the light units and the decal nodes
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

#include <stdlib.h>

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "assetcookerOGRECOMMON_CSceneLookCook.h"
#include "gucefMATERIAL_CSceneLookDefinition.h"

#include "TestCookerSupport.h"
#include "TestCookLook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef MATERIAL::CSceneLookDefinition TDefinition;
typedef MATERIAL::CLookSettings TRuntimeLook;

const CORE::CString LevelFolder = "pack/Fx/Level/";
const CORE::CString LookResource = "pack/Fx/Level/Level.guplook.json";

/** Hands out the values 1.0, 1.25, 1.5 ...: every field of a settings structure gets a value of its own, so a field that is not mapped shows */
class CValueSource
{
    public:

    CValueSource( void ) : m_next( 0 ) {}

    Float32 Next( void ) { ++m_next; return 1.0f + 0.25f * (Float32) m_next; }

    void Fill( Float32* values, UInt32 count ) { for ( UInt32 i=0; i<count; ++i ) values[ i ] = Next(); }

    private:

    UInt32 m_next;
};

/*-------------------------------------------------------------------------*/

/** The number after the marker in the text */
bool
NumberAfter( const CORE::CString& text, const CORE::CString& marker, Float32& value )
{
    const Int32 at = text.HasSubstr( marker );
    if ( at < 0 )
        return false;
    const CORE::CString rest = text.SubstrFromRange( (UInt32) at + marker.Length(), text.Length() );
    value = (Float32) strtod( rest.C_String(), GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Same( const Float32* a, const Float32* b, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( a[ i ] != b[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Every field of the look settings with a value of its own, none a default */
void
FillLook( CAssetLookSettings& look )
{
    CValueSource values;
    look.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE | CAssetLookSettings::OVERRIDE_GRADING | CAssetLookSettings::OVERRIDE_TONEMAP |
                     CAssetLookSettings::OVERRIDE_BLOOM | CAssetLookSettings::OVERRIDE_VIGNETTE | CAssetLookSettings::OVERRIDE_FOG | CAssetLookSettings::OVERRIDE_INDIRECT;
    look.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
    look.exposureEv100 = values.Next();
    look.exposureMinEv100 = values.Next();
    look.exposureMaxEv100 = values.Next();
    look.exposureCompensation = values.Next();
    look.adaptationSpeedUp = values.Next();
    look.adaptationSpeedDown = values.Next();
    look.histogramLowPercent = values.Next();
    look.histogramHighPercent = values.Next() + 50.0f;
    look.centreWeighted = true;
    look.tonemapper = CAssetLookSettings::TONEMAPPER_CUSTOM;
    look.filmSlope = values.Next();
    look.filmToe = values.Next();
    look.filmShoulder = values.Next();
    look.filmBlackClip = values.Next();
    look.filmWhiteClip = values.Next();
    look.customCurveGamma = values.Next();
    look.blueCorrection = values.Next();
    look.expandGamut = values.Next();
    look.whiteBalanceModel = CAssetLookSettings::WHITEBALANCE_UNITY;
    look.whiteTemperature = values.Next();
    look.whiteTint = values.Next();
    values.Fill( look.saturation, 4 );
    values.Fill( look.contrast, 4 );
    values.Fill( look.gamma, 4 );
    values.Fill( look.gain, 4 );
    values.Fill( look.offset, 4 );
    for ( UInt32 v=0; v<CAssetLookSettings::RANGEVALUE_COUNT; ++v )
    {
        values.Fill( look.shadows[ v ], 4 );
        values.Fill( look.midtones[ v ], 4 );
        values.Fill( look.highlights[ v ], 4 );
    }
    look.shadowsMax = values.Next();
    look.highlightsMin = values.Next();
    look.highlightsMax = values.Next();
    values.Fill( look.colourFilter, 3 );
    look.hueShift = values.Next();
    look.gradingLutIntensity = values.Next();
    look.bloomIntensity = values.Next();
    look.bloomThreshold = values.Next();
    look.bloomScatter = values.Next();
    values.Fill( look.bloomTint, 3 );
    look.bloomKernel = 1;
    look.vignetteIntensity = values.Next();
    look.vignetteSmoothness = values.Next();
    values.Fill( look.vignetteColour, 3 );
    values.Fill( look.indirectDiffuseColour, 3 );
    look.indirectDiffuseIntensity = values.Next();
    look.reflectionIntensity = values.Next();
    look.notConverted.SetAttribute( "depthOfField", true );
}

/*-------------------------------------------------------------------------*/

bool
SameLook( const CAssetLookSettings& a, const TRuntimeLook& b, const CORE::CString& lutName )
{
    bool same = a.overrides == b.overrides && (UInt32) a.exposureMode == (UInt32) b.exposureMode && a.exposureEv100 == b.exposureEv100 &&
                a.exposureMinEv100 == b.exposureMinEv100 && a.exposureMaxEv100 == b.exposureMaxEv100 && a.exposureCompensation == b.exposureCompensation &&
                a.adaptationSpeedUp == b.adaptationSpeedUp && a.adaptationSpeedDown == b.adaptationSpeedDown && a.histogramLowPercent == b.histogramLowPercent &&
                a.histogramHighPercent == b.histogramHighPercent && a.centreWeighted == b.centreWeighted;
    same = same && (UInt32) a.tonemapper == (UInt32) b.tonemapper && a.filmSlope == b.filmSlope && a.filmToe == b.filmToe && a.filmShoulder == b.filmShoulder &&
           a.filmBlackClip == b.filmBlackClip && a.filmWhiteClip == b.filmWhiteClip && a.customCurveGamma == b.customCurveGamma &&
           a.blueCorrection == b.blueCorrection && a.expandGamut == b.expandGamut;
    same = same && (UInt32) a.whiteBalanceModel == (UInt32) b.whiteBalanceModel && a.whiteTemperature == b.whiteTemperature && a.whiteTint == b.whiteTint &&
           Same( a.saturation, b.saturation, 4 ) && Same( a.contrast, b.contrast, 4 ) && Same( a.gamma, b.gamma, 4 ) && Same( a.gain, b.gain, 4 ) &&
           Same( a.offset, b.offset, 4 );
    for ( UInt32 v=0; v<CAssetLookSettings::RANGEVALUE_COUNT; ++v )
        same = same && Same( a.shadows[ v ], b.shadows[ v ], 4 ) && Same( a.midtones[ v ], b.midtones[ v ], 4 ) && Same( a.highlights[ v ], b.highlights[ v ], 4 );
    same = same && a.shadowsMax == b.shadowsMax && a.highlightsMin == b.highlightsMin && a.highlightsMax == b.highlightsMax &&
           Same( a.colourFilter, b.colourFilter, 3 ) && a.hueShift == b.hueShift && b.gradingLutTexture == lutName && a.gradingLutIntensity == b.gradingLutIntensity;
    same = same && a.bloomIntensity == b.bloomIntensity && a.bloomThreshold == b.bloomThreshold && a.bloomScatter == b.bloomScatter &&
           Same( a.bloomTint, b.bloomTint, 3 ) && a.bloomKernel == b.bloomKernel && a.vignetteIntensity == b.vignetteIntensity &&
           a.vignetteSmoothness == b.vignetteSmoothness && Same( a.vignetteColour, b.vignetteColour, 3 );
    same = same && Same( a.indirectDiffuseColour, b.indirectDiffuseColour, 3 ) && a.indirectDiffuseIntensity == b.indirectDiffuseIntensity &&
           a.reflectionIntensity == b.reflectionIntensity;
    return same;
}

/*-------------------------------------------------------------------------*/

void
AddCubeTexture( CAssetScene& scene, const CORE::CString& caseFolder, const CORE::CString& name, UInt8 red )
{
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
        WriteTestPng( "work/" + caseFolder + "/src/sky/" + name + CORE::UInt32ToString( f ) + ".png", 4, 4, red, (UInt8) ( 20 * ( f + 1 ) ), 100, 255 );
    CAssetTexture cube;
    cube.name = name;
    cube.shape = TEXTURESHAPE_CUBE;
    cube.faceSize = 4;
    cube.width = cube.height = 4;
    cube.usage = TEXTUREUSAGE_COLOUR;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
        cube.faceFiles.push_back( "work/" + caseFolder + "/src/sky/" + name + CORE::UInt32ToString( f ) + ".png" );
    scene.textures.push_back( cube );
}

/*-------------------------------------------------------------------------*/

UInt32
AddPictureTexture( CAssetScene& scene, const CORE::CString& caseFolder, const CORE::CString& name, UInt8 red )
{
    WriteTestPng( "work/" + caseFolder + "/src/tex/" + name + ".png", 4, 4, red, 80, 120, 255 );
    CAssetTexture texture;
    texture.name = name;
    texture.sources.push_back( "work/" + caseFolder + "/src/tex/" + name + ".png" );
    texture.usage = TEXTUREUSAGE_COLOUR;
    scene.textures.push_back( texture );
    return (UInt32) scene.textures.size() - 1;
}

/*-------------------------------------------------------------------------*/

/**
 *  A level with the nodes "PointLight" (a point light of 'pointIntensity'), "Sun" (a directional light of 'sunIntensity'), "Volume"
 *  and "Decal" below the root "Level"
 */
void
BuildLookScene( CAssetScene& scene, Float32 pointIntensity, Float32 sunIntensity )
{
    const UInt32 root = scene.AddNode( "Level" );
    const UInt32 point = scene.AddNode( "PointLight", (Int32) root );
    const UInt32 sun = scene.AddNode( "Sun", (Int32) root );
    scene.AddNode( "Volume", (Int32) root );
    scene.AddNode( "Decal", (Int32) root );

    CAssetLight pointLight;
    pointLight.name = "PointLight";
    pointLight.type = LIGHTTYPE_POINT;
    pointLight.intensity = pointIntensity;
    pointLight.range = 12.0f;
    scene.lights.push_back( pointLight );
    scene.nodes[ point ].light = 0;

    CAssetLight sunLight;
    sunLight.name = "Sun";
    sunLight.type = LIGHTTYPE_DIRECTIONAL;
    sunLight.intensity = sunIntensity;
    scene.lights.push_back( sunLight );
    scene.nodes[ sun ].light = 1;
}

/*-------------------------------------------------------------------------*/

/** Cooks the scene into the work folder of the case, which the caller has made (MakeWorkFolder()) */
bool
CookLookScene( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty )
{
    CCookSettings settings;
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

/*-------------------------------------------------------------------------*/

bool
LoadLook( const CORE::CString& caseFolder, TDefinition& definition )
{
    CORE::CString problem;
    return TDefinition::Load( GetProfileDir( caseFolder ) + "/" + LookResource, definition, problem );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookLookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Look" );

    GUCEF_TESTFW_TESTCASE( "Look: physical lights keep their candela and lux as the power scale with the constant attenuation of 0.0001" )
    try
    {
        MakeWorkFolder( "look_physical" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 100000.0f );
        scene.environment.lightingUnits = "physical";
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_physical", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetProfileDir( "look_physical" ) + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "<light name=\"PointLight\" type=\"point\" powerScale=\"8\">" ) >= 0 );
        // the number format is the shortest that reads back as the same value (100000 is 1e+05)
        Float32 sunPower = 0.0f;
        ASSERT_TRUE( NumberAfter( text, "<light name=\"Sun\" type=\"directional\" powerScale=\"", sunPower ) && 100000.0f == sunPower );
        ASSERT_TRUE( text.HasSubstr( "<lightAttenuation range=\"12\" constant=\"0.0001\" linear=\"0\" quadratic=\"1\" />" ) >= 0 );
        ASSERT_FALSE( text.HasSubstr( "constant=\"1\"" ) >= 0 );
        // the units are all there is to the look: the file holds them
        TDefinition definition;
        ASSERT_TRUE( LoadLook( "look_physical", definition ) );
        ASSERT_TRUE( definition.IsPhysical() );
        ASSERT_TRUE( text.HasSubstr( "name=\"sceneLook\" data=\"" + LookResource + "\"" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: relative lights are multiplied by pi, the constant attenuation is 0.0001 as well" )
    try
    {
        MakeWorkFolder( "look_relative" );
        CAssetScene scene;
        BuildLookScene( scene, 1.0f, 2.0f );
        scene.environment.lightingUnits = "relative";
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_relative", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetProfileDir( "look_relative" ) + "/" + LevelFolder + "Level.scene" );
        Float32 power = 0.0f;
        ASSERT_TRUE( NumberAfter( text, "<light name=\"PointLight\" type=\"point\" powerScale=\"", power ) && Near( power, 3.14159265f, 1.0e-5f ) );
        ASSERT_TRUE( NumberAfter( text, "<light name=\"Sun\" type=\"directional\" powerScale=\"", power ) && Near( power, 6.2831853f, 1.0e-5f ) );
        ASSERT_TRUE( text.HasSubstr( "constant=\"0.0001\"" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a scene without lighting units and look data keeps the power scale and the attenuation as before, with no look file and no scene property" )
    try
    {
        MakeWorkFolder( "look_none" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_none", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "look_none" ) + "/" + LevelFolder;
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "<light name=\"PointLight\" type=\"point\" powerScale=\"8\">" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<lightAttenuation range=\"12\" constant=\"1\" linear=\"0\" quadratic=\"1\" />" ) >= 0 );
        ASSERT_FALSE( text.HasSubstr( "sceneLook" ) >= 0 );
        ASSERT_FALSE( VfsFileExists( folder + "Level.guplook.json" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a fixed exposure of EV100 12 is a .guplook with exposureEv100 12 that the runtime loads, named in the scene user data" )
    try
    {
        MakeWorkFolder( "look_ev" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        scene.environment.lightingUnits = "physical";
        scene.environment.look.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE;
        scene.environment.look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
        scene.environment.look.exposureEv100 = 12.0f;
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_ev", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "look_ev" );
        ASSERT_TRUE( VfsFileExists( profileDir + "/" + LookResource ) );
        ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + LookResource ) );
        const CORE::CString json = ReadVfsText( profileDir + "/" + LookResource );
        ASSERT_TRUE( json.HasSubstr( "\"exposureEv100\"" ) >= 0 );
        TDefinition definition;
        ASSERT_TRUE( LoadLook( "look_ev", definition ) );
        ASSERT_TRUE( definition.look.overrides == TRuntimeLook::OVERRIDE_EXPOSURE && TRuntimeLook::EXPOSUREMODE_FIXED == definition.look.exposureMode );
        ASSERT_TRUE( Near( definition.look.exposureEv100, 12.0f ) );
        const CORE::CString text = ReadVfsText( profileDir + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "<property type=\"str\" name=\"sceneLook\" data=\"" + LookResource + "\" />" ) >= 0 );
        // the scene file lists the look as one of its references
        ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + LevelFolder + "Level.scene" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: every field of the look settings, including the white balance model, the custom curve gamma, the blue correction, the gamut expansion, the highlights maximum and the indirect light, reaches the runtime settings" )
    try
    {
        CAssetLookSettings source;
        FillLook( source );
        TRuntimeLook mapped;
        OGRECOMMON::CSceneLookCook::MapLook( source, "pack/lut.png", mapped );
        ASSERT_TRUE( SameLook( source, mapped, "pack/lut.png" ) );
        ASSERT_TRUE( TRuntimeLook::WHITEBALANCE_UNITY == mapped.whiteBalanceModel && TRuntimeLook::TONEMAPPER_CUSTOM == mapped.tonemapper );
        ASSERT_TRUE( mapped.notConverted.IsAttribute( "depthOfField" ) );
        // the defaults of the two structures are the same, so a source that sets nothing maps to settings that set nothing
        CAssetLookSettings defaults;
        TRuntimeLook mappedDefaults;
        OGRECOMMON::CSceneLookCook::MapLook( defaults, CORE::CString::Empty, mappedDefaults );
        ASSERT_TRUE( SameLook( defaults, mappedDefaults, CORE::CString::Empty ) );
        ASSERT_TRUE( mappedDefaults.IsEmpty() );
        CORE::CString problem;
        ASSERT_TRUE( mapped.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the enumerations of the intermediate map to the runtime enumerations of the same name" )
    try
    {
        for ( UInt32 m=0; m<=CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM; ++m )
        {
            CAssetLookSettings source;
            source.exposureMode = (CAssetLookSettings::EExposureMode) m;
            TRuntimeLook mapped;
            OGRECOMMON::CSceneLookCook::MapLook( source, CORE::CString::Empty, mapped );
            ASSERT_TRUE( m == (UInt32) mapped.exposureMode );
        }
        CAssetLookSettings tonemapped;
        TRuntimeLook out;
        tonemapped.tonemapper = CAssetLookSettings::TONEMAPPER_ACES;
        OGRECOMMON::CSceneLookCook::MapLook( tonemapped, CORE::CString::Empty, out );
        ASSERT_TRUE( TRuntimeLook::TONEMAPPER_ACES == out.tonemapper );
        tonemapped.tonemapper = CAssetLookSettings::TONEMAPPER_NEUTRAL;
        OGRECOMMON::CSceneLookCook::MapLook( tonemapped, CORE::CString::Empty, out );
        ASSERT_TRUE( TRuntimeLook::TONEMAPPER_NEUTRAL == out.tonemapper );
        tonemapped.tonemapper = CAssetLookSettings::TONEMAPPER_UNREAL_FILMIC;
        OGRECOMMON::CSceneLookCook::MapLook( tonemapped, CORE::CString::Empty, out );
        ASSERT_TRUE( TRuntimeLook::TONEMAPPER_UNREAL_FILMIC == out.tonemapper );

        CAssetEnvironment environment;
        TDefinition::SFog fog;
        const CAssetEnvironment::EFogMode fogModes[] = { CAssetEnvironment::FOGMODE_NONE, CAssetEnvironment::FOGMODE_EXP, CAssetEnvironment::FOGMODE_EXP2, CAssetEnvironment::FOGMODE_LINEAR };
        const TDefinition::EFogMode runtimeFogModes[] = { TDefinition::FOGMODE_NONE, TDefinition::FOGMODE_EXP, TDefinition::FOGMODE_EXP2, TDefinition::FOGMODE_LINEAR };
        for ( UInt32 f=0; f<4; ++f )
        {
            environment.fogMode = fogModes[ f ];
            OGRECOMMON::CSceneLookCook::MapFog( environment, fog );
            ASSERT_TRUE( runtimeFogModes[ f ] == fog.mode );
        }
        CAssetCloudLayer clouds;
        TDefinition::SCloudLayer mappedClouds;
        clouds.kind = CAssetCloudLayer::CLOUDS_LAYER2D;
        OGRECOMMON::CSceneLookCook::MapClouds( clouds, mappedClouds );
        ASSERT_TRUE( TDefinition::CLOUDS_LAYER2D == mappedClouds.kind );
        clouds.kind = CAssetCloudLayer::CLOUDS_VOLUMETRIC;
        OGRECOMMON::CSceneLookCook::MapClouds( clouds, mappedClouds );
        ASSERT_TRUE( TDefinition::CLOUDS_VOLUMETRIC == mappedClouds.kind );

        CAssetLookVolume volume;
        TDefinition::SVolume mappedVolume;
        volume.falloff = CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE;
        volume.shape = CAssetLookVolume::SHAPE_SPHERE;
        OGRECOMMON::CSceneLookCook::MapVolume( volume, mappedVolume );
        ASSERT_TRUE( TDefinition::SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE == mappedVolume.falloff && TDefinition::SVolume::SHAPE_SPHERE == mappedVolume.shape );
        volume.falloff = CAssetLookVolume::FALLOFF_QUADRATIC;
        OGRECOMMON::CSceneLookCook::MapVolume( volume, mappedVolume );
        ASSERT_TRUE( TDefinition::SVolume::FALLOFF_QUADRATIC == mappedVolume.falloff );
        volume.falloff = CAssetLookVolume::FALLOFF_LINEAR;
        volume.weight = 1.5f;
        OGRECOMMON::CSceneLookCook::MapVolume( volume, mappedVolume );
        ASSERT_TRUE( TDefinition::SVolume::FALLOFF_LINEAR == mappedVolume.falloff && 1.0f == mappedVolume.weight );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the fog, the sun, the ambient light and the sky of the environment are in the file, a cube sky and the sky light cube are cooked as six faces each, the sky light settings map one to one" )
    try
    {
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        const UInt32 sunNode = scene.FindNode( "Sun" );
        MakeWorkFolder( "look_sky" );
        AddCubeTexture( scene, "look_sky", "Sky", 10 );
        AddCubeTexture( scene, "look_sky", "Probe", 200 );
        CAssetEnvironment& env = scene.environment;
        env.lightingUnits = "physical";
        env.sunNode = (Int32) sunNode;
        env.fogMode = CAssetEnvironment::FOGMODE_EXP2;
        env.fogDensity = 0.002f;
        env.fogStart = 3.0f;
        env.fogEnd = 900.0f;
        env.fogHeight = 12.0f;
        env.fogHeightFalloff = 0.2f;
        env.fogMaxOpacity = 0.75f;
        env.fogColour[ 0 ] = 0.25f; env.fogColour[ 1 ] = 0.5f; env.fogColour[ 2 ] = 0.75f;
        env.fogDirectionalInscattering[ 0 ] = 0.5f; env.fogDirectionalInscattering[ 1 ] = 0.25f; env.fogDirectionalInscattering[ 2 ] = 0.125f;
        env.fogDirectionalExponent = 9.0f;
        env.fogDirectionalStart = 40.0f;
        env.fogSecondDensity = 0.004f;
        env.fogSecondHeightFalloff = 0.5f;
        env.fogSecondHeightOffset = 7.0f;
        env.hasAmbient = true;
        env.ambientColour[ 0 ] = 0.25f; env.ambientColour[ 1 ] = 0.5f; env.ambientColour[ 2 ] = 1.5f;
        env.skyKind = "cubemap";
        env.skyTexture = 0;
        env.skyIntensity = 3.0f;
        env.sky.textureRotation = 0.5f;
        env.sky.textureIntensity = 2.0f;
        env.sky.ambientFromSky = true;
        env.sky.skyLightCubemap = 1;
        env.sky.skyLightCubemapAngle = 0.75f;
        env.sky.skyLightIntensity = 2.5f;
        env.sky.skyLightRecaptureAngle = 0.125f;
        env.sky.skyLightRecaptureInterval = 30.0f;
        env.sky.clouds.kind = CAssetCloudLayer::CLOUDS_VOLUMETRIC;
        env.sky.clouds.thickness = 2000.0f;
        env.sky.clouds.coverage = 0.6f;
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_sky", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );

        TDefinition definition;
        ASSERT_TRUE( LoadLook( "look_sky", definition ) );
        ASSERT_TRUE( definition.IsPhysical() && "Sun" == definition.sunNode );
        ASSERT_TRUE( TDefinition::FOGMODE_EXP2 == definition.fog.mode && Near( definition.fog.density, 0.002f ) && Near( definition.fog.start, 3.0f ) && Near( definition.fog.end, 900.0f ) );
        ASSERT_TRUE( Near( definition.fog.height, 12.0f ) && Near( definition.fog.heightFalloff, 0.2f ) && Near( definition.fog.maxOpacity, 0.75f ) );
        ASSERT_TRUE( Near( definition.fog.colour[ 1 ], 0.5f ) && Near( definition.fog.directionalInscattering[ 0 ], 0.5f ) && Near( definition.fog.directionalExponent, 9.0f ) );
        ASSERT_TRUE( Near( definition.fog.directionalStart, 40.0f ) && Near( definition.fog.secondDensity, 0.004f ) && Near( definition.fog.secondHeightFalloff, 0.5f ) && Near( definition.fog.secondHeightOffset, 7.0f ) );
        ASSERT_TRUE( definition.ambient.hasAmbient && definition.ambient.fromSky && Near( definition.ambient.colour[ 2 ], 1.5f ) );
        ASSERT_TRUE( "cubemap" == definition.sky.kind && Near( definition.sky.intensity, 3.0f ) && Near( definition.sky.textureRotation, 0.5f ) && Near( definition.sky.textureIntensity, 2.0f ) );
        ASSERT_TRUE( TDefinition::CLOUDS_VOLUMETRIC == definition.sky.clouds.kind && Near( definition.sky.clouds.thickness, 2000.0f ) && Near( definition.sky.clouds.coverage, 0.6f ) );

        // the sky light settings map one to one, the cube is the cooked name of its six faces
        ASSERT_TRUE( Near( definition.sky.skyLightCubemapAngle, 0.75f ) && Near( definition.sky.skyLightIntensity, 2.5f ) );
        ASSERT_TRUE( Near( definition.sky.skyLightRecaptureAngle, 0.125f ) && Near( definition.sky.skyLightRecaptureInterval, 30.0f ) );
        ASSERT_TRUE( "pack/sky/Sky.png" == definition.sky.texture && "pack/sky/Probe.png" == definition.sky.skyLightCubemap );
        const CORE::CString profileDir = GetProfileDir( "look_sky" );
        const char* const suffixes[ 6 ] = { "_rt", "_lf", "_up", "_dn", "_fr", "_bk" };
        for ( UInt32 f=0; f<6; ++f )
        {
            const CORE::CString sky = profileDir + "/pack/sky/Sky" + suffixes[ f ] + ".png";
            const CORE::CString probe = profileDir + "/pack/sky/Probe" + suffixes[ f ] + ".png";
            ASSERT_TRUE( VfsFileExists( sky ) && VfsFileExists( probe ) );
            // each file is registered once, whoever cooked it
            ASSERT_TRUE( ReportHasFile( report, sky ) && ReportHasFile( report, probe ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the look of the environment with every field set, the grading lookup table texture and the indirect light, reach the file" )
    try
    {
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        MakeWorkFolder( "look_grading" );
        const UInt32 lut = AddPictureTexture( scene, "look_grading", "lut", 120 );
        FillLook( scene.environment.look );
        scene.environment.look.gradingLut = (Int32) lut;
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_grading", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        TDefinition definition;
        ASSERT_TRUE( LoadLook( "look_grading", definition ) );
        ASSERT_TRUE( "pack/tex/lut.png" == definition.look.gradingLutTexture );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "look_grading" ) + "/pack/tex/lut.png" ) );
        ASSERT_TRUE( SameLook( scene.environment.look, definition.look, "pack/tex/lut.png" ) );
        ASSERT_TRUE( Near( definition.look.indirectDiffuseColour[ 1 ], scene.environment.look.indirectDiffuseColour[ 1 ] ) );
        ASSERT_TRUE( ( definition.look.overrides & TRuntimeLook::OVERRIDE_INDIRECT ) != 0 );
        ASSERT_TRUE( definition.look.notConverted.IsAttribute( "depthOfField" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a look volume is the written name of its node with its shape, extents, blend distance, falloff, priority, weight and look; a volume without a valid shape is left out and reported" )
    try
    {
        MakeWorkFolder( "look_volume" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        CAssetLookVolume box;
        box.node = (Int32) scene.FindNode( "Volume" );
        box.shape = CAssetLookVolume::SHAPE_BOX;
        box.extents[ 0 ] = 10.0f; box.extents[ 1 ] = 4.0f; box.extents[ 2 ] = 6.0f;
        box.blendDistance = 2.5f;
        box.falloff = CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE;
        box.priority = 3.0f;
        box.weight = 0.5f;
        box.settings.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE | CAssetLookSettings::OVERRIDE_GRADING;
        box.settings.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
        box.settings.exposureEv100 = 9.0f;
        box.settings.whiteBalanceModel = CAssetLookSettings::WHITEBALANCE_UNITY;
        box.settings.whiteTemperature = 20.0f;
        box.settings.highlightsMax = 5.0f;
        scene.lookVolumes.push_back( box );
        CAssetLookVolume empty = box;
        empty.node = (Int32) scene.FindNode( "Decal" );
        empty.extents[ 1 ] = 0.0f;
        scene.lookVolumes.push_back( empty );
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_volume", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );

        TDefinition definition;
        ASSERT_TRUE( LoadLook( "look_volume", definition ) );
        ASSERT_TRUE( 1 == definition.volumes.size() );
        const TDefinition::SVolume& volume = definition.volumes[ 0 ];
        ASSERT_TRUE( "Volume" == volume.node && TDefinition::SVolume::SHAPE_BOX == volume.shape );
        ASSERT_TRUE( Near( volume.extents[ 0 ], 10.0f ) && Near( volume.extents[ 1 ], 4.0f ) && Near( volume.extents[ 2 ], 6.0f ) );
        ASSERT_TRUE( Near( volume.blendDistance, 2.5f ) && TDefinition::SVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE == volume.falloff );
        ASSERT_TRUE( Near( volume.priority, 3.0f ) && Near( volume.weight, 0.5f ) );
        ASSERT_TRUE( TRuntimeLook::WHITEBALANCE_UNITY == volume.look.whiteBalanceModel && Near( volume.look.whiteTemperature, 20.0f ) && Near( volume.look.highlightsMax, 5.0f ) );
        ASSERT_TRUE( Near( volume.look.exposureEv100, 9.0f ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the volume is left out" ) );
        // the volumes are the whole look: no environment, so no environment values were invented
        ASSERT_TRUE( definition.look.IsEmpty() && TDefinition::FOGMODE_NONE == definition.fog.mode && definition.sky.kind.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the data node codec of the setting chooses the extension of the file, an unregistered codec is an error and writes no look" )
    try
    {
        MakeWorkFolder( "look_codec" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        scene.environment.lightingUnits = "physical";
        CConversionReport report;
        ASSERT_FALSE( CookLookScene( "look_codec", scene, report, "nosuchcodec" ) && !report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "nosuchcodec" ) );
        const CORE::CString folder = GetProfileDir( "look_codec" ) + "/" + LevelFolder;
        ASSERT_FALSE( VfsFileExists( folder + "Level.guplook.nosuchcodec" ) || VfsFileExists( folder + "Level.guplook.json" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a decal node gets the user data of its decal, the material by its cooked name; a node that does not receive decals and a sky mesh keep their flags" )
    try
    {
        MakeWorkFolder( "look_decal" );
        CAssetScene scene;
        BuildLookScene( scene, 8.0f, 3.0f );
        CAssetMaterial material;
        material.name = "Stain";
        scene.materials.push_back( material );
        CAssetDecal decal;
        decal.name = "Stain";
        decal.material = 0;
        decal.size[ 0 ] = 2.0f; decal.size[ 1 ] = 3.0f; decal.size[ 2 ] = 4.0f;
        decal.offset[ 2 ] = 1.5f;
        decal.uvScale[ 0 ] = 2.0f; decal.uvScale[ 1 ] = 0.5f;
        decal.uvOffset[ 0 ] = 0.25f; decal.uvOffset[ 1 ] = 0.75f;
        decal.sortOrder = 4;
        decal.opacity = 0.8f;
        decal.fadeScreenSize = 0.01f;
        decal.fadeStartDelay = 1.0f;
        decal.fadeDuration = 5.0f;
        decal.drawDistance = 80.0f;
        decal.fadeScale = 0.5f;
        decal.startAngleFade = 60.0f;
        decal.endAngleFade = 85.0f;
        decal.affects = CAssetDecal::AFFECTS_BASECOLOUR | CAssetDecal::AFFECTS_NORMAL;
        decal.affectsTransparency = true;
        decal.layerMask = 6;
        scene.decals.push_back( decal );
        scene.nodes[ scene.FindNode( "Decal" ) ].decal = 0;
        const UInt32 dome = scene.AddNode( "SkyDome", (Int32) scene.FindNode( "Level" ) );
        scene.nodes[ dome ].extras.SetAttribute( "skyMesh", true );
        scene.nodes[ dome ].extras.SetAttribute( "receivesDecals", false );
        CConversionReport report;
        ASSERT_TRUE( CookLookScene( "look_decal", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString text = ReadVfsText( GetProfileDir( "look_decal" ) + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "name=\"decalMaterial\" data=\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"decalSize\" data=\"2 3 4\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"decalOffset\" data=\"0 0 1.5\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"decalUv\" data=\"2 0.5 0.25 0.75\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"int\" name=\"decalSortOrder\" data=\"4\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"float\" name=\"decalOpacity\" data=\"" + CCanonicalJson::FormatFloat32( 0.8f ) + "\"" ) >= 0 );
        // the lists are numbers with blanks between them, in the shortest format that reads back as the same value
        Float32 fade[ 5 ];
        ASSERT_TRUE( NumberAfter( text, "name=\"decalFade\" data=\"", fade[ 0 ] ) );
        {
            const Int32 at = text.HasSubstr( "name=\"decalFade\" data=\"" );
            const CORE::CString list = text.SubstrFromRange( (UInt32) at + 23, text.Length() ).ParseElements( '"', false )[ 0 ];
            const CORE::CString::StringVector parts = list.ParseElements( ' ', false );
            ASSERT_TRUE( 5 == parts.size() );
            for ( size_t i=0; i<parts.size() && i<5; ++i )
                fade[ i ] = (Float32) strtod( parts[ i ].C_String(), GUCEF_NULL );
            ASSERT_TRUE( Near( fade[ 0 ], 0.01f ) && Near( fade[ 1 ], 1.0f ) && Near( fade[ 2 ], 5.0f ) && Near( fade[ 3 ], 80.0f ) && Near( fade[ 4 ], 0.5f ) );
        }
        {
            const Int32 at = text.HasSubstr( "name=\"decalAngleFade\" data=\"" );
            ASSERT_TRUE( at >= 0 );
            const CORE::CString list = text.SubstrFromRange( (UInt32) at + 28, text.Length() ).ParseElements( '"', false )[ 0 ];
            const CORE::CString::StringVector parts = list.ParseElements( ' ', false );
            ASSERT_TRUE( 2 == parts.size() && Near( (Float32) strtod( parts[ 0 ].C_String(), GUCEF_NULL ), 60.0f ) && Near( (Float32) strtod( parts[ 1 ].C_String(), GUCEF_NULL ), 85.0f ) );
        }
        ASSERT_TRUE( text.HasSubstr( "type=\"int\" name=\"decalAffects\" data=\"3\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"int\" name=\"decalLayerMask\" data=\"6\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"bool\" name=\"decalAffectsTransparency\" data=\"true\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"bool\" name=\"skyMesh\" data=\"true\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"bool\" name=\"receivesDecals\" data=\"false\"" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
