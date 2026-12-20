/*
 *  assetpluginUNREAL_TestApp: Tests of the look, sky and decal converters of levels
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <math.h>

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_CUnrealPostProcessConverter.h"
#include "assetpluginUNREAL_CUnrealDecalConverter.h"
#include "assetpluginUNREAL_CUnrealSkyConverter.h"
#include "assetpluginUNREAL_CUnrealEnvironmentConverter.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_CUnrealTransformMath.h"

#include "TestUnrealLook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
AddNumber( CORE::CDataNode& parent, const char* name, Float64 value )
{GUCEF_TRACE;

    parent.AddChildWithValue( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddBool( CORE::CDataNode& parent, const char* name, bool value )
{GUCEF_TRACE;

    parent.AddChildWithValue( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
AddText( CORE::CDataNode& parent, const char* name, const char* value )
{GUCEF_TRACE;

    parent.AddChildWithValue( CORE::CString( name ), CORE::CVariant( CORE::CString( value ) ) );
}

/*-------------------------------------------------------------------------*/

/** A struct property with the components as attributes, as CUnrealPropertyReader writes Color and LinearColor */
static CORE::CDataNode*
AddColour( CORE::CDataNode& parent, const char* name, Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    CORE::CDataNode* node = parent.AddChild( CORE::CString( name ) );
    node->SetAttribute( "r", r );
    node->SetAttribute( "g", g );
    node->SetAttribute( "b", b );
    node->SetAttribute( "a", 255.0f );
    return node;
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance )
{GUCEF_TRACE;

    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

/** A post process volume with unbound settings: 'settings' are the children of its Settings struct */
static bool
AddUnbound( CAssetScene& scene, CORE::CDataNode& props, bool ue5, CORE::CString::StringVector* notConverted = GUCEF_NULL )
{GUCEF_TRACE;

    AddBool( props, "bUnbound", true );
    CUnrealObjectProperties view( props );
    const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
    CORE::CString note;
    return CUnrealEnvironmentConverter::Add( view, "PostProcessVolume", translation, -1, scene, note, ue5, GUCEF_NULL, notConverted );
}

/*-------------------------------------------------------------------------*/

static void
Override( CORE::CDataNode& settings, const char* name, Float64 value )
{GUCEF_TRACE;

    AddBool( settings, ( CORE::CString( "bOverride_" ) + name ).C_String(), true );
    AddNumber( settings, name, value );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealLookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Look: the exposure limits of a package are EV100 in UE5 and luminance in UE4, equal limits are a fixed exposure" )
    try
    {
        for ( UInt32 version=0; version<2; ++version )
        {
            const bool ue5 = 0 == version;
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            Override( *settings, "AutoExposureMinBrightness", 1.0 );
            Override( *settings, "AutoExposureMaxBrightness", 1.0 );
            ASSERT_TRUE( AddUnbound( scene, props, ue5 ) );
            const CAssetLookSettings& look = scene.environment.look;
            ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == look.exposureMode );
            // a luminance of 1 cd/m2 is EV100 3: log2( 1 * 100 / 12.5 )
            ASSERT_TRUE( Near( ue5 ? 1.0 : 3.0, look.exposureEv100, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: manual exposure is the EV100 of the physical camera, the bias is the compensation, an override without a value takes the default" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            AddBool( *settings, "bOverride_AutoExposureMethod", true );
            AddText( *settings, "AutoExposureMethod", "AEM_Manual" );
            Override( *settings, "AutoExposureBias", 1.0 );
            ASSERT_TRUE( AddUnbound( scene, props, true ) );
            const CAssetLookSettings& look = scene.environment.look;
            ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == look.exposureMode );
            // f/4, 1/60 s, ISO 100
            ASSERT_TRUE( Near( 9.907, look.exposureEv100, 1e-3 ) );
            ASSERT_TRUE( Near( 1.0, look.exposureCompensation, 1e-6 ) );
            ASSERT_TRUE( Near( 9.907, CUnrealPostProcessConverter::CameraEv100( 4.0, 60.0, 100.0 ), 1e-3 ) );
            ASSERT_TRUE( Near( 3.0, CUnrealPostProcessConverter::LuminanceToEv100( 1.0 ), 1e-6 ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            AddBool( *settings, "bOverride_BloomIntensity", true );
            ASSERT_TRUE( AddUnbound( scene, props, true ) );
            ASSERT_TRUE( Near( 0.675, scene.environment.look.bloomIntensity, 1e-6 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the indirect lighting colour and intensity scale the baked indirect diffuse lighting" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            AddBool( *settings, "bOverride_IndirectLightingColor", true );
            AddColour( *settings, "IndirectLightingColor", 0.5f, 0.75f, 1.0f );
            Override( *settings, "IndirectLightingIntensity", 2.5 );
            CORE::CString::StringVector names;
            ASSERT_TRUE( AddUnbound( scene, props, true, &names ) );
            const CAssetLookSettings& look = scene.environment.look;
            ASSERT_TRUE( 0 != ( look.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) );
            ASSERT_TRUE( Near( 0.5, look.indirectDiffuseColour[ 0 ], 1e-6 ) && Near( 0.75, look.indirectDiffuseColour[ 1 ], 1e-6 ) && Near( 1.0, look.indirectDiffuseColour[ 2 ], 1e-6 ) );
            ASSERT_TRUE( Near( 2.5, look.indirectDiffuseIntensity, 1e-6 ) );
            ASSERT_TRUE( names.empty() );
        }
        {
            // an override without a value is the default of the engine, white and 1
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            AddBool( *settings, "bOverride_IndirectLightingIntensity", true );
            ASSERT_TRUE( AddUnbound( scene, props, true ) );
            const CAssetLookSettings& look = scene.environment.look;
            ASSERT_TRUE( 0 != ( look.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) );
            ASSERT_TRUE( Near( 1.0, look.indirectDiffuseIntensity, 1e-6 ) && Near( 1.0, look.indirectDiffuseColour[ 1 ], 1e-6 ) );
        }
        {
            // not overridden: the group stays unset
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CORE::CDataNode* settings = props.AddChild( "Settings" );
            AddNumber( *settings, "IndirectLightingIntensity", 3.0 );
            Override( *settings, "BloomIntensity", 2.0 );
            ASSERT_TRUE( AddUnbound( scene, props, true ) );
            ASSERT_TRUE( 0 == ( scene.environment.look.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) );
            ASSERT_TRUE( Near( 1.0, scene.environment.look.indirectDiffuseIntensity, 1e-6 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: settings that nothing applies are named, not lost" )
    try
    {
        CAssetScene scene;
        CORE::CDataNode props( "props" );
        CORE::CDataNode* settings = props.AddChild( "Settings" );
        Override( *settings, "AmbientOcclusionIntensity", 0.5 );
        Override( *settings, "BloomIntensity", 2.0 );
        CORE::CString::StringVector names;
        ASSERT_TRUE( AddUnbound( scene, props, true, &names ) );
        ASSERT_TRUE( 1 == names.size() && "AmbientOcclusionIntensity" == names[ 0 ] );
        ASSERT_TRUE( Near( 2.0, scene.environment.look.bloomIntensity, 1e-6 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the scene colour tint is a linear colour, read as r, g, b" )
    try
    {
        CAssetScene scene;
        CORE::CDataNode props( "props" );
        CORE::CDataNode* settings = props.AddChild( "Settings" );
        AddBool( *settings, "bOverride_SceneColorTint", true );
        AddColour( *settings, "SceneColorTint", 0.25f, 0.5f, 0.75f );
        CORE::CString::StringVector names;
        ASSERT_TRUE( AddUnbound( scene, props, true, &names ) );
        const CAssetLookSettings& look = scene.environment.look;
        ASSERT_TRUE( 0 != ( look.overrides & CAssetLookSettings::OVERRIDE_GRADING ) );
        ASSERT_TRUE( Near( 0.25, look.colourFilter[ 0 ], 1e-6 ) && Near( 0.5, look.colourFilter[ 1 ], 1e-6 ) && Near( 0.75, look.colourFilter[ 2 ], 1e-6 ) );
        ASSERT_TRUE( names.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a post process volume with bounds becomes a look volume of the size of its brush" )
    try
    {
        CAssetScene scene;
        const UInt32 node = scene.AddNode( "Volume" );
        CORE::CDataNode props( "props" );
        AddNumber( props, "BlendRadius", 100.0 );
        AddNumber( props, "Priority", 2.0 );
        CORE::CDataNode* settings = props.AddChild( "Settings" );
        Override( *settings, "AutoExposureBias", 2.0 );
        CUnrealObjectProperties view( props );
        const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
        const Float64 size[ 3 ] = { 400.0, 200.0, 100.0 };
        CORE::CString note;
        ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "PostProcessVolume", translation, (Int32) node, scene, note, true, size ) );
        ASSERT_TRUE( 1 == scene.lookVolumes.size() );
        const CAssetLookVolume& volume = scene.lookVolumes[ 0 ];
        ASSERT_TRUE( volume.node == (Int32) node && CAssetLookVolume::SHAPE_BOX == volume.shape );
        ASSERT_TRUE( Near( 400.0, volume.extents[ 0 ], 1e-3 ) && Near( 200.0, volume.extents[ 1 ], 1e-3 ) && Near( 100.0, volume.extents[ 2 ], 1e-3 ) );
        ASSERT_TRUE( Near( 100.0, volume.blendDistance, 1e-3 ) && Near( 2.0, volume.priority, 1e-6 ) && Near( 1.0, volume.weight, 1e-6 ) );
        ASSERT_TRUE( Near( 2.0, volume.settings.exposureCompensation, 1e-6 ) );
        // the environment itself keeps no look
        ASSERT_TRUE( scene.environment.look.IsEmpty() );
        // the same volume without a size stays data of its node
        CAssetScene without;
        const UInt32 other = without.AddNode( "Volume" );
        ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "PostProcessVolume", translation, (Int32) other, without, note, true ) );
        ASSERT_TRUE( without.lookVolumes.empty() && GUCEF_NULL != without.nodes[ other ].extras.FindChild( "postProcess" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sky: the atmosphere without properties is the Earth, the colours scale per kilometre to per metre" )
    try
    {
        const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            CUnrealObjectProperties view( props );
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "SkyAtmosphereComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( "atmosphere" == scene.environment.skyKind );
            const CAssetSky& sky = scene.environment.sky;
            ASSERT_TRUE( Near( 3.31e-5, sky.rayleighScattering[ 2 ], 1e-8 ) );
            ASSERT_TRUE( Near( 6360000.0, sky.groundSphereRadius, 1.0 ) && Near( 60000.0, sky.atmosphereHeight, 1.0 ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddColour( props, "RayleighScattering", 0.17529f, 0.40961f, 1.0f );
            AddNumber( props, "RayleighScatteringScale", 0.0331 );
            CUnrealObjectProperties view( props );
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "SkyAtmosphereComponent", translation, -1, scene, note ) );
            const CAssetSky& sky = scene.environment.sky;
            ASSERT_TRUE( Near( 5.802e-6, sky.rayleighScattering[ 0 ], 1e-8 ) && Near( 1.3558e-5, sky.rayleighScattering[ 1 ], 1e-8 ) && Near( 3.31e-5, sky.rayleighScattering[ 2 ], 1e-8 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sky: volumetric clouds in metres, a custom cloud material is named and approximated" )
    try
    {
        const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddNumber( props, "LayerBottomAltitude", 7.0 );
            CUnrealObjectProperties view( props );
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "VolumetricCloudComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( Near( 7000.0, scene.environment.sky.clouds.bottomAltitude, 1e-2 ) );
            ASSERT_TRUE( scene.environment.sky.clouds.sourceMaterial.IsNULLOrEmpty() );
        }
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddText( props, "Material", "/Game/Sky/M_MyClouds" );
            CUnrealObjectProperties view( props );
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "VolumetricCloudComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( "/Game/Sky/M_MyClouds" == scene.environment.sky.clouds.sourceMaterial );
            ASSERT_TRUE( !note.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sky: the sky sphere Blueprint gives a sphere sky with the height of the sun and the light it names" )
    try
    {
        CAssetScene scene;
        CORE::CDataNode props( "props" );
        AddNumber( props, "Sun height", 0.6835 );
        AddBool( props, "Colors determined by sun position", true );
        AddText( props, "Directional light actor", "/Game/Maps/Main.Main:PersistentLevel.DirectionalLight_1" );
        CUnrealObjectProperties view( props );
        CORE::CString reference, note;
        CUnrealEnvironmentConverter::AddSkySphere( view, scene, reference, note );
        ASSERT_TRUE( "sphere" == scene.environment.skyKind );
        ASSERT_TRUE( scene.environment.sky.coloursFromSun );
        ASSERT_TRUE( Near( asin( 0.6835 ), scene.environment.sky.sunElevation, 1e-5 ) );
        ASSERT_TRUE( "/Game/Maps/Main.Main:PersistentLevel.DirectionalLight_1" == reference );
        ASSERT_TRUE( CUnrealSkyConverter::IsSkySphereClassPath( "/Engine/EngineSky/BP_Sky_Sphere.BP_Sky_Sphere_C" ) );
        ASSERT_TRUE( !CUnrealSkyConverter::IsSkySphereClassPath( "/Game/Props/BP_Door.BP_Door_C" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decals: the size is baked from the half extents and the scale of the component, the node turns the projection onto the forward axis" )
    try
    {
        CAssetScene scene;
        const UInt32 component = scene.AddNode( "Decal_Comp" );
        CORE::CDataNode props( "props" );
        AddNumber( props, "SortOrder", -1.0 );
        CUnrealObjectProperties view( props );
        const Float64 scale[ 3 ] = { 1.0, 2.0, 2.0 };
        ASSERT_TRUE( 0 == CUnrealDecalConverter::AddToScene( view, component, scale, -1, scene ) );
        ASSERT_TRUE( 1 == scene.decals.size() );
        const CAssetDecal& decal = scene.decals[ 0 ];
        // the default half extents are 128, 256, 256
        ASSERT_TRUE( Near( 1024.0, decal.size[ 0 ], 1e-3 ) && Near( 1024.0, decal.size[ 1 ], 1e-3 ) && Near( 256.0, decal.size[ 2 ], 1e-3 ) );
        ASSERT_TRUE( -1 == decal.sortOrder );
        const Int32 child = scene.FindNode( "Decal_Comp.decal" );
        ASSERT_TRUE( child >= 0 && scene.nodes[ (size_t) child ].parent == (Int32) component && 0 == scene.nodes[ (size_t) child ].decal );
        // the inverse of the scale keeps the box at the baked size; a quarter turn about Z: the forward axis of the node (-Y) is -X of the component
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( (UInt32) child );
        ASSERT_TRUE( Near( 0.0, world( 1, 1 ), 1e-4 ) && Near( 0.0, world( 2, 1 ), 1e-4 ) );
        ASSERT_TRUE( Near( -1.0, -world( 0, 1 ) / 0.5, 1e-4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
