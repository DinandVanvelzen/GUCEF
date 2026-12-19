/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the light profiles of a scene: the .gupies files and the light user data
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

#include "Ogre.h"
#include "OgreCodec.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CAssetLightProfile.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "gucefMATERIAL_CLightProfile.h"
#include "pluginglueOGRE_CLightProfileBinder.h"

#include "TestCookerSupport.h"
#include "TestCookLightProfile.h"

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

typedef MATERIAL::CLightProfile TRuntimeProfile;

const CORE::CString LevelFolder = "pack/Fx/Level/";
const char* const Group = "LightProfileGroup";

/** A profile over 7 vertical angles and 4 horizontal columns: every intensity of its own, the maximum 1 */
CAssetLightProfile
MakeProfile2D( const CORE::CString& name )
{
    CAssetLightProfile profile;
    profile.name = name;
    profile.source = "ies";
    const Float32 vertical[ 7 ] = { 0.0f, 20.0f, 45.0f, 70.0f, 90.0f, 135.0f, 180.0f };
    const Float32 horizontal[ 4 ] = { 0.0f, 90.0f, 180.0f, 270.0f };
    for ( UInt32 v=0; v<7; ++v )
        profile.verticalAngles.push_back( vertical[ v ] );
    for ( UInt32 h=0; h<4; ++h )
        profile.horizontalAngles.push_back( horizontal[ h ] );
    for ( UInt32 h=0; h<4; ++h )
        for ( UInt32 v=0; v<7; ++v )
            profile.candela.push_back( 1.0f - 0.0357f * (Float32) ( h * 7 + v ) );
    profile.maxCandela = 1250.5f;
    profile.lumens = 800.0f;
    profile.multiplier = 1.5f;
    return profile;
}

/*-------------------------------------------------------------------------*/

/** A profile that is the same all around: no horizontal angles */
CAssetLightProfile
MakeProfileSymmetric( const CORE::CString& name )
{
    CAssetLightProfile profile;
    profile.name = name;
    profile.source = "unreal";
    const Float32 vertical[ 5 ] = { 0.0f, 30.0f, 60.0f, 120.0f, 180.0f };
    const Float32 values[ 5 ] = { 1.0f, 0.8f, 0.35f, 0.05f, 0.0f };
    for ( UInt32 v=0; v<5; ++v )
    {
        profile.verticalAngles.push_back( vertical[ v ] );
        profile.candela.push_back( values[ v ] );
    }
    profile.maxCandela = 300.0f;
    return profile;
}

/*-------------------------------------------------------------------------*/

/** A level with the nodes "Spot" (a spot light) and "Bulb" (a point light) below the root "Level"; 'spotProfile' and 'bulbProfile' are their profile indices */
void
BuildProfileScene( CAssetScene& scene, Int32 spotProfile, Int32 bulbProfile )
{
    const UInt32 root = scene.AddNode( "Level" );
    const UInt32 spot = scene.AddNode( "Spot", (Int32) root );
    const UInt32 bulb = scene.AddNode( "Bulb", (Int32) root );

    CAssetLight spotLight;
    spotLight.name = "Spot";
    spotLight.type = LIGHTTYPE_SPOT;
    spotLight.intensity = 500.0f;
    spotLight.range = 15.0f;
    spotLight.outerConeAngle = 0.7f;
    spotLight.lightProfile = spotProfile;
    scene.lights.push_back( spotLight );
    scene.nodes[ spot ].light = 0;

    CAssetLight bulbLight;
    bulbLight.name = "Bulb";
    bulbLight.type = LIGHTTYPE_POINT;
    bulbLight.intensity = 80.0f;
    bulbLight.range = 9.0f;
    bulbLight.lightProfile = bulbProfile;
    scene.lights.push_back( bulbLight );
    scene.nodes[ bulb ].light = 1;
}

/*-------------------------------------------------------------------------*/

bool
CookProfileScene( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty )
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

/** Reads a cooked .gupies into the runtime profile */
bool
LoadRuntimeProfile( const CORE::CString& vfsPath, TRuntimeProfile& profile )
{
    CORE::CDataNode document;
    return CDataFileCodec::Load( vfsPath, document ) && profile.Deserialize( document );
}

/*-------------------------------------------------------------------------*/

/** Whether the runtime profile gives the intensities of the source profile on a grid of angles over and beyond the range, the horizontal angle wrapping */
bool
SameOnGrid( const CAssetLightProfile& source, const TRuntimeProfile& runtime )
{
    for ( Int32 v=-4; v<=52; ++v )
        for ( Int32 h=-8; h<=24; ++h )
        {
            const Float32 vertical = 3.75f * (Float32) v;
            const Float32 horizontal = 22.5f * (Float32) h;
            if ( !Near( source.Evaluate( vertical, horizontal ), runtime.Evaluate( vertical, horizontal ), 1e-6f ) )
                return false;
        }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The number of times the text holds the marker */
UInt32
CountOf( const CORE::CString& text, const CORE::CString& marker )
{
    UInt32 count = 0;
    Int32 at = text.HasSubstr( marker );
    while ( at >= 0 )
    {
        ++count;
        const UInt32 next = (UInt32) at + marker.Length();
        const Int32 more = text.SubstrFromRange( next, text.Length() ).HasSubstr( marker );
        at = more < 0 ? -1 : (Int32) next + more;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** The text of the light element with the name */
CORE::CString
LightElement( const CORE::CString& scene, const CORE::CString& name )
{
    const Int32 start = scene.HasSubstr( "<light name=\"" + name + "\"" );
    if ( start < 0 )
        return CORE::CString::Empty;
    const CORE::CString rest = scene.SubstrFromRange( (UInt32) start, scene.Length() );
    const Int32 end = rest.HasSubstr( "</light>" );
    return end < 0 ? rest : rest.SubstrFromRange( 0, (UInt32) end );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookLightProfileTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.LightProfile" );

    GUCEF_TESTFW_TESTCASE( "Light profile: a scene with two lights and one profile gets a .gupies that the runtime MATERIAL::CLightProfile evaluates like CAssetLightProfile, the light with the profile has the user data, the other has none" )
    try
    {
        MakeWorkFolder( "ies_one" );
        CAssetScene scene;
        const CAssetLightProfile source = MakeProfile2D( "Lamp" );
        scene.lightProfiles.push_back( source );
        BuildProfileScene( scene, 0, -1 );
        CConversionReport report;
        ASSERT_TRUE( CookProfileScene( "ies_one", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString profileDir = GetProfileDir( "ies_one" );
        const CORE::CString resource = LevelFolder + "Lamp.gupies.json";
        ASSERT_TRUE( VfsFileExists( profileDir + "/" + resource ) );
        ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + resource ) );
        TRuntimeProfile runtime;
        ASSERT_TRUE( LoadRuntimeProfile( profileDir + "/" + resource, runtime ) );
        CORE::CString problem;
        ASSERT_TRUE( runtime.IsValid( problem ) );
        ASSERT_TRUE( "Lamp" == runtime.GetName() );
        ASSERT_TRUE( Near( runtime.GetMaxCandela(), 1250.5f ) && Near( runtime.GetLumens(), 800.0f ) && Near( runtime.GetMultiplier(), 1.5f ) );
        ASSERT_TRUE( runtime.GetVerticalAngles().size() == source.verticalAngles.size() && runtime.GetHorizontalAngles().size() == source.horizontalAngles.size() );
        ASSERT_FALSE( runtime.IsSymmetric() );
        ASSERT_TRUE( SameOnGrid( source, runtime ) );

        // the scene names the file on the light that has the profile, once, and lists it as a reference
        const CORE::CString text = ReadVfsText( profileDir + "/" + LevelFolder + "Level.scene" );
        const CORE::CString spot = LightElement( text, "Spot" );
        const CORE::CString bulb = LightElement( text, "Bulb" );
        ASSERT_FALSE( spot.IsNULLOrEmpty() || bulb.IsNULLOrEmpty() );
        ASSERT_TRUE( spot.HasSubstr( "<userData>" ) >= 0 && spot.HasSubstr( "<property type=\"str\" name=\"lightProfile\" data=\"" + resource + "\" />" ) >= 0 );
        ASSERT_TRUE( bulb.HasSubstr( "userData" ) < 0 && bulb.HasSubstr( "lightProfile" ) < 0 );
        ASSERT_TRUE( 1 == CountOf( text, "lightProfile" ) );
        ASSERT_TRUE( ReportHasFile( report, profileDir + "/" + LevelFolder + "Level.scene" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light profile: the DotScene loader gives the light the user data under the key the runtime binder reads, and the file of the name is the profile" )
    try
    {
        MakeWorkFolder( "ies_load" );
        CAssetScene scene;
        scene.lightProfiles.push_back( MakeProfileSymmetric( "Cone" ) );
        BuildProfileScene( scene, -1, 0 );
        CConversionReport report;
        ASSERT_TRUE( CookProfileScene( "ies_load", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "ies_load" );
        ASSERT_TRUE( UseOgreGroup( Group, profileDir, false ) );

        Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName( Group );
        Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager();
        Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( ( LevelFolder + "Level.scene" ).STL_String(), Group );
        Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( sceneManager->getRootSceneNode() ) );
        ASSERT_TRUE( sceneManager->hasLight( "Spot" ) && sceneManager->hasLight( "Bulb" ) );
        if ( sceneManager->hasLight( "Spot" ) && sceneManager->hasLight( "Bulb" ) )
        {
            const Ogre::Any bound = sceneManager->getLight( "Bulb" )->getUserObjectBindings().getUserAny( PLUGINGLUE::OGRE::CLightProfileBinder::GetUserDataKey() );
            ASSERT_TRUE( bound.has_value() && ( LevelFolder + "Cone.gupies.json" ).STL_String() == Ogre::any_cast< Ogre::String >( bound ) );
            ASSERT_FALSE( sceneManager->getLight( "Spot" )->getUserObjectBindings().getUserAny( PLUGINGLUE::OGRE::CLightProfileBinder::GetUserDataKey() ).has_value() );
        }
        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( Group );

        // a profile that is the same all around
        TRuntimeProfile runtime;
        ASSERT_TRUE( LoadRuntimeProfile( profileDir + "/" + LevelFolder + "Cone.gupies.json", runtime ) );
        ASSERT_TRUE( runtime.IsSymmetric() && 1 == runtime.GetColumnCount() );
        ASSERT_TRUE( SameOnGrid( scene.lightProfiles[ 0 ], runtime ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light profile: two lights with two profiles, one profile shared by two lights; each light names the file of its own profile" )
    try
    {
        MakeWorkFolder( "ies_two" );
        CAssetScene scene;
        scene.lightProfiles.push_back( MakeProfile2D( "Wide" ) );
        scene.lightProfiles.push_back( MakeProfileSymmetric( "Narrow" ) );
        BuildProfileScene( scene, 1, 0 );
        CConversionReport report;
        ASSERT_TRUE( CookProfileScene( "ies_two", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "ies_two" );
        ASSERT_TRUE( VfsFileExists( profileDir + "/" + LevelFolder + "Wide.gupies.json" ) && VfsFileExists( profileDir + "/" + LevelFolder + "Narrow.gupies.json" ) );
        const CORE::CString text = ReadVfsText( profileDir + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( LightElement( text, "Spot" ).HasSubstr( "data=\"" + LevelFolder + "Narrow.gupies.json\"" ) >= 0 );
        ASSERT_TRUE( LightElement( text, "Bulb" ).HasSubstr( "data=\"" + LevelFolder + "Wide.gupies.json\"" ) >= 0 );
        TRuntimeProfile wide;
        TRuntimeProfile narrow;
        ASSERT_TRUE( LoadRuntimeProfile( profileDir + "/" + LevelFolder + "Wide.gupies.json", wide ) && LoadRuntimeProfile( profileDir + "/" + LevelFolder + "Narrow.gupies.json", narrow ) );
        ASSERT_TRUE( SameOnGrid( scene.lightProfiles[ 0 ], wide ) && SameOnGrid( scene.lightProfiles[ 1 ], narrow ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light profile: the data node codec of the setting is the last extension (a binary codec gives .gupies.dnc that the runtime reads), an unregistered codec is an error and writes no file" )
    try
    {
        MakeWorkFolder( "ies_dnc" );
        CAssetScene scene;
        const CAssetLightProfile source = MakeProfile2D( "Lamp" );
        scene.lightProfiles.push_back( source );
        BuildProfileScene( scene, 0, -1 );
        CConversionReport report;
        ASSERT_TRUE( CookProfileScene( "ies_dnc", scene, report, "dnc" ) );
        const CORE::CString resource = LevelFolder + "Lamp.gupies.dnc";
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "ies_dnc" ) + "/" + resource ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "ies_dnc" ) + "/" + LevelFolder + "Lamp.gupies.json" ) );
        TRuntimeProfile runtime;
        ASSERT_TRUE( LoadRuntimeProfile( GetProfileDir( "ies_dnc" ) + "/" + resource, runtime ) );
        ASSERT_TRUE( SameOnGrid( source, runtime ) );
        ASSERT_TRUE( ReadVfsText( GetProfileDir( "ies_dnc" ) + "/" + LevelFolder + "Level.scene" ).HasSubstr( "data=\"" + resource + "\"" ) >= 0 );

        MakeWorkFolder( "ies_nocodec" );
        CAssetScene other;
        other.lightProfiles.push_back( source );
        BuildProfileScene( other, 0, -1 );
        CConversionReport refused;
        ASSERT_FALSE( CookProfileScene( "ies_nocodec", other, refused, "nosuchcodec" ) && !refused.HasFailures() );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_ERROR, "nosuchcodec" ) );
        const CORE::CString folder = GetProfileDir( "ies_nocodec" ) + "/" + LevelFolder;
        ASSERT_FALSE( VfsFileExists( folder + "Lamp.gupies.nosuchcodec" ) || VfsFileExists( folder + "Lamp.gupies.json" ) );
        ASSERT_TRUE( ReadVfsText( folder + "Level.scene" ).HasSubstr( "lightProfile" ) < 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light profile: a profile that is not valid and a light profile index that is no profile are reported, the lights get no user data, a scene without profiles gets no file" )
    try
    {
        MakeWorkFolder( "ies_bad" );
        CAssetScene scene;
        CAssetLightProfile broken = MakeProfile2D( "Broken" );
        broken.candela.pop_back();
        scene.lightProfiles.push_back( broken );
        BuildProfileScene( scene, 0, 7 );
        CConversionReport report;
        ASSERT_TRUE( CookProfileScene( "ies_bad", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "light profile Broken" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "light profile index 7" ) );
        const CORE::CString profileDir = GetProfileDir( "ies_bad" );
        ASSERT_FALSE( VfsFileExists( profileDir + "/" + LevelFolder + "Broken.gupies.json" ) );
        ASSERT_TRUE( ReadVfsText( profileDir + "/" + LevelFolder + "Level.scene" ).HasSubstr( "lightProfile" ) < 0 );

        MakeWorkFolder( "ies_none" );
        CAssetScene plain;
        BuildProfileScene( plain, -1, -1 );
        CConversionReport none;
        ASSERT_TRUE( CookProfileScene( "ies_none", plain, none ) );
        ASSERT_FALSE( none.HasFailures() );
        ASSERT_TRUE( ReadVfsText( GetProfileDir( "ies_none" ) + "/" + LevelFolder + "Level.scene" ).HasSubstr( "lightProfile" ) < 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
