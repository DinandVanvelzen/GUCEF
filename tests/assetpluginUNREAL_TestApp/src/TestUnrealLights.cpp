/*
 *  assetpluginUNREAL_TestApp: Tests of the light and environment converters of levels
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

#include "assetpluginUNREAL_CUnrealLightConverter.h"
#include "assetpluginUNREAL_CUnrealEnvironmentConverter.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_CUnrealTransformMath.h"

#include "TestUnrealLights.h"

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

/** A scene with an actor node and a component node below it; the component node index */
static UInt32
MakeScene( CAssetScene& scene )
{GUCEF_TRACE;

    const UInt32 actor = scene.AddNode( "Actor" );
    return scene.AddNode( "Comp", (Int32) actor );
}

/*-------------------------------------------------------------------------*/

static UInt32
CountOf( const CORE::CDataNode& counts, const char* kind )
{GUCEF_TRACE;

    const CORE::CDataNode* child = counts.FindChild( CORE::CString( kind ) );
    return GUCEF_NULL == child ? 0 : child->GetAttributeValue( "count" ).AsUInt32( 0, true );
}

/*-------------------------------------------------------------------------*/

/** Converts one light component; the light of the new light node, NULL when no light was added */
static const CAssetLight*
ConvertLight( CAssetScene& scene, const CORE::CDataNode& props, const char* className, bool isUe5, CORE::CDataNode& counts, Int32& lightNode )
{GUCEF_TRACE;

    const UInt32 component = MakeScene( scene );
    CUnrealObjectProperties view( props );
    lightNode = CUnrealLightConverter::AddLight( view, CORE::CString( className ), isUe5, component, scene, counts );
    if ( lightNode < 0 )
        return GUCEF_NULL;
    const Int32 lightIndex = scene.nodes[ lightNode ].light;
    return lightIndex < 0 ? GUCEF_NULL : &scene.lights[ lightIndex ];
}

/*-------------------------------------------------------------------------*/

/** The world forward of a node: its world transform applied to (0,-1,0) */
static void
WorldForward( const CAssetScene& scene, UInt32 node, Float32 out[ 3 ] )
{GUCEF_TRACE;

    const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( node );
    out[ 0 ] = -world( 0, 1 );
    out[ 1 ] = -world( 1, 1 );
    out[ 2 ] = -world( 2, 1 );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealLightsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Light intensity: units to candela" )
    try
    {
        bool approximated = false;
        ASSERT_TRUE( Near( 8.0, CUnrealLightConverter::ToCandela( 5000.0, "ELightUnits::Unitless", "PointLightComponent", 0, 44, 64, 64, approximated ), 1e-6 ) && !approximated );
        ASSERT_TRUE( Near( 12.0, CUnrealLightConverter::ToCandela( 12.0, "ELightUnits::Candelas", "PointLightComponent", 0, 44, 64, 64, approximated ), 1e-6 ) );
        ASSERT_TRUE( Near( 79.577, CUnrealLightConverter::ToCandela( 1000.0, "ELightUnits::Lumens", "PointLightComponent", 0, 44, 64, 64, approximated ), 1e-3 ) );
        ASSERT_TRUE( Near( 567.07, CUnrealLightConverter::ToCandela( 1000.0, "ELightUnits::Lumens", "SpotLightComponent", 0, 44, 64, 64, approximated ), 1e-2 ) );
        ASSERT_TRUE( Near( 318.31, CUnrealLightConverter::ToCandela( 1000.0, "ELightUnits::Lumens", "RectLightComponent", 0, 44, 64, 64, approximated ), 1e-2 ) );
        ASSERT_TRUE( !approximated );
        ASSERT_TRUE( Near( 2.0, CUnrealLightConverter::ToCandela( 4.0, "ELightUnits::EV", "PointLightComponent", 0, 44, 64, 64, approximated ), 1e-9 ) && approximated );
        approximated = false;
        ASSERT_TRUE( Near( 1000.0, CUnrealLightConverter::ToCandela( 5000.0, "ELightUnits::Nits", "RectLightComponent", 0, 44, 50, 40, approximated ), 1e-9 ) && approximated );
        // an inner angle above the outer one widens the outer one by 0.001 rad: the spot stays finite
        ASSERT_TRUE( CUnrealLightConverter::ToCandela( 1000.0, "ELightUnits::Lumens", "SpotLightComponent", 50, 44, 64, 64, approximated ) > 0.0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light components: types, defaults, cone, rectangle" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            Int32 node = -1;
            const CAssetLight* light = ConvertLight( scene, props, "PointLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && LIGHTTYPE_POINT == light->type );
            ASSERT_TRUE( Near( 8.0, light->intensity, 1e-5 ) );                 // an absent intensity is 5000 unitless
            ASSERT_TRUE( Near( 1000.0, light->range, 1e-3 ) );
            ASSERT_TRUE( Near( 1.0, light->colour[ 0 ], 1e-6 ) && Near( 1.0, light->colour[ 2 ], 1e-6 ) );
            ASSERT_TRUE( 1 == CountOf( counts, "point" ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            AddNumber( props, "Intensity", 1000.0 );
            AddText( props, "IntensityUnits", "ELightUnits::Lumens" );
            AddNumber( props, "OuterConeAngle", 44.0 );
            AddNumber( props, "SourceRadius", 3.0 );
            Int32 node = -1;
            const CAssetLight* light = ConvertLight( scene, props, "SpotLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && LIGHTTYPE_SPOT == light->type );
            ASSERT_TRUE( Near( 567.07, light->intensity, 1e-2 ) );
            ASSERT_TRUE( Near( 0.0, light->innerConeAngle, 1e-6 ) && Near( 0.76794, light->outerConeAngle, 1e-4 ) );
            ASSERT_TRUE( Near( 3.0, light->sourceRadius, 1e-6 ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            AddNumber( props, "Intensity", 1000.0 );
            AddText( props, "IntensityUnits", "ELightUnits::Lumens" );
            Int32 node = -1;
            const CAssetLight* light = ConvertLight( scene, props, "RectLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && LIGHTTYPE_RECT == light->type );
            ASSERT_TRUE( Near( 318.31, light->intensity, 1e-2 ) );
            ASSERT_TRUE( Near( 64.0, light->sourceWidth, 1e-4 ) && Near( 64.0, light->sourceHeight, 1e-4 ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            Int32 node = -1;
            const CAssetLight* light = ConvertLight( scene, props, "DirectionalLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && LIGHTTYPE_DIRECTIONAL == light->type && Near( 10.0, light->intensity, 1e-5 ) && 0.0f == light->range );
            CAssetScene scene4;
            light = ConvertLight( scene4, props, "DirectionalLightComponent", false, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && Near( 3.1415927, light->intensity, 1e-5 ) );
            AddNumber( props, "Intensity", 3.0 );
            CAssetScene sceneLux;
            light = ConvertLight( sceneLux, props, "DirectionalLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && Near( 3.0, light->intensity, 1e-5 ) );     // lux as is
        }
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            Int32 node = -1;
            ASSERT_TRUE( GUCEF_NULL == ConvertLight( scene, props, "StaticMeshComponent", true, counts, node ) && -1 == node );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light colour: sRGB bytes, temperature" )
    try
    {
        {
            CORE::CDataNode props( "props" );
            AddColour( props, "LightColor", 255.0f, 200.0f, 100.0f );
            CUnrealObjectProperties view( props );
            Float32 colour[ 3 ];
            bool approximated = true;
            CUnrealLightConverter::LightColour( view, colour, approximated );
            ASSERT_TRUE( Near( 1.0, colour[ 0 ], 1e-4 ) && Near( 0.57758, colour[ 1 ], 1e-4 ) && Near( 0.12744, colour[ 2 ], 1e-4 ) );
            ASSERT_TRUE( !approximated );
        }
        {
            CORE::CDataNode props( "props" );
            AddBool( props, "bUseTemperature", true );
            AddNumber( props, "Temperature", 3000.0 );
            CUnrealObjectProperties view( props );
            Float32 colour[ 3 ];
            bool approximated = false;
            CUnrealLightConverter::LightColour( view, colour, approximated );
            ASSERT_TRUE( Near( 1.76965, colour[ 0 ], 1e-3 ) && Near( 0.84472, colour[ 1 ], 1e-3 ) && Near( 0.27070, colour[ 2 ], 1e-3 ) );
            ASSERT_TRUE( approximated );
        }
        {
            Float64 colour[ 3 ];
            CUnrealLightConverter::TemperatureColour( 6500.0, colour );
            ASSERT_TRUE( Near( 1.04399, colour[ 0 ], 1e-3 ) && Near( 0.98329, colour[ 1 ], 1e-3 ) && Near( 1.03594, colour[ 2 ], 1e-3 ) );
            // clamped to 1000 K .. 15000 K
            Float64 low[ 3 ], clampedLow[ 3 ], high[ 3 ], clampedHigh[ 3 ];
            CUnrealLightConverter::TemperatureColour( 10.0, low );
            CUnrealLightConverter::TemperatureColour( 1000.0, clampedLow );
            CUnrealLightConverter::TemperatureColour( 90000.0, high );
            CUnrealLightConverter::TemperatureColour( 15000.0, clampedHigh );
            ASSERT_TRUE( low[ 0 ] == clampedLow[ 0 ] && high[ 2 ] == clampedHigh[ 2 ] );
        }
        {
            // the colour of the temperature reaches the light of the scene
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            AddBool( props, "bUseTemperature", true );
            AddNumber( props, "Temperature", 3000.0 );
            Int32 node = -1;
            const CAssetLight* light = ConvertLight( scene, props, "PointLightComponent", true, counts, node );
            ASSERT_TRUE( GUCEF_NULL != light && Near( 1.76965, light->colour[ 0 ], 1e-3 ) );
            ASSERT_TRUE( 1 == CountOf( counts, "ApproximatedColour" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light node: affects world, direction, extras" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            AddBool( props, "bAffectsWorld", false );
            Int32 node = 5;
            ASSERT_TRUE( GUCEF_NULL == ConvertLight( scene, props, "PointLightComponent", true, counts, node ) && -1 == node );
            ASSERT_TRUE( scene.lights.empty() && 1 == CountOf( counts, "NotAffectingWorld" ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            const UInt32 actor = scene.AddNode( "Actor" );
            const UInt32 component = scene.AddNode( "Comp", (Int32) actor );
            const Float64 none[ 3 ] = { 0.0, 0.0, 0.0 };
            const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
            Float64 pitch[ 4 ];
            CUnrealTransformMath::RotatorToQuat( -90.0, 0.0, 0.0, pitch );
            CUnrealTransformMath::SetNodeTransform( scene.nodes[ actor ], none, pitch, one );
            AddBool( props, "bUseInverseSquaredFalloff", false );
            AddNumber( props, "LightFalloffExponent", 4.0 );
            AddText( props, "IESTexture", "/Game/IES/Profile" );
            CUnrealObjectProperties view( props );
            const Int32 lightNode = CUnrealLightConverter::AddLight( view, "SpotLightComponent", true, component, scene, counts );
            ASSERT_TRUE( lightNode >= 0 && "Comp.light" == scene.nodes[ lightNode ].name && (Int32) component == scene.nodes[ lightNode ].parent );
            const MATH::TFloat32Transform3D& transform = scene.nodes[ lightNode ].transform;
            ASSERT_TRUE( Near( 0.0, transform.rotation.x, 1e-5 ) && Near( 0.0, transform.rotation.y, 1e-5 ) );
            ASSERT_TRUE( Near( 0.70711, transform.rotation.z, 1e-4 ) && Near( 0.70711, transform.rotation.w, 1e-4 ) );
            // the actor pitched down 90 degrees shines down
            Float32 forward[ 3 ];
            WorldForward( scene, (UInt32) lightNode, forward );
            ASSERT_TRUE( Near( 0.0, forward[ 0 ], 1e-4 ) && Near( 0.0, forward[ 1 ], 1e-4 ) && Near( -1.0, forward[ 2 ], 1e-4 ) );
            ASSERT_TRUE( 1 == CountOf( counts, "ExponentFalloff" ) && 1 == CountOf( counts, "IesProfile" ) );
            ASSERT_TRUE( Near( 4.0, scene.nodes[ lightNode ].extras.GetAttributeValue( "lightFalloffExponent" ).AsFloat64( 0.0 ), 1e-5 ) );
            ASSERT_TRUE( "/Game/IES/Profile" == scene.nodes[ lightNode ].extras.GetAttributeValue( "iesTexture" ).AsString() );
        }
        {
            // without rotation the light shines along +X of the component
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), props( "props" );
            Int32 node = -1;
            ConvertLight( scene, props, "DirectionalLightComponent", true, counts, node );
            Float32 forward[ 3 ];
            WorldForward( scene, (UInt32) node, forward );
            ASSERT_TRUE( Near( 1.0, forward[ 0 ], 1e-4 ) && Near( 0.0, forward[ 1 ], 1e-4 ) && Near( 0.0, forward[ 2 ], 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: exponential height fog" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddNumber( props, "FogDensity", 0.02 );
            AddNumber( props, "FogHeightFalloff", 0.2 );
            CUnrealObjectProperties view( props );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 250.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "ExponentialHeightFogComponent", translation, -1, scene, note ) );
            const CAssetEnvironment& env = scene.environment;
            ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP == env.fogMode );
            ASSERT_TRUE( Near( 0.0013863, env.fogDensity, 1e-6 ) );
            ASSERT_TRUE( Near( 2.5, env.fogHeight, 1e-5 ) && Near( 0.2 / 1000.0 * 100.0 * 0.693147180559945, env.fogHeightFalloff, 1e-6 ) && Near( 1.0, env.fogMaxOpacity, 1e-6 ) );
            ASSERT_TRUE( Near( 0.447, env.fogColour[ 0 ], 1e-4 ) && Near( 0.638, env.fogColour[ 1 ], 1e-4 ) && Near( 1.0, env.fogColour[ 2 ], 1e-4 ) );
            ASSERT_TRUE( !note.IsNULLOrEmpty() && !env.IsEmpty() );
            // the second fog is left out
            CORE::CDataNode second( "props" );
            AddNumber( second, "FogDensity", 0.5 );
            CUnrealObjectProperties secondView( second );
            CORE::CString secondNote;
            ASSERT_TRUE( !CUnrealEnvironmentConverter::Add( secondView, "ExponentialHeightFogComponent", translation, -1, scene, secondNote ) );
            ASSERT_TRUE( !secondNote.IsNULLOrEmpty() && Near( 0.0013863, env.fogDensity, 1e-6 ) );
        }
        {
            // the luminance of UE5.1 wins over the colour, start distance and cutoff in metres
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddColour( props, "FogInscatteringColor", 0.1f, 0.2f, 0.3f );
            AddColour( props, "FogInscatteringLuminance", 0.5f, 0.6f, 0.7f );
            AddNumber( props, "StartDistance", 500.0 );
            AddNumber( props, "FogCutoffDistance", 20000.0 );
            AddNumber( props, "FogMaxOpacity", 0.75 );
            CUnrealObjectProperties view( props );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "ExponentialHeightFogComponent", translation, -1, scene, note ) );
            const CAssetEnvironment& env = scene.environment;
            ASSERT_TRUE( Near( 0.5, env.fogColour[ 0 ], 1e-4 ) && Near( 0.6, env.fogColour[ 1 ], 1e-4 ) && Near( 0.7, env.fogColour[ 2 ], 1e-4 ) );
            ASSERT_TRUE( Near( 5.0, env.fogStart, 1e-4 ) && Near( 200.0, env.fogEnd, 1e-3 ) && Near( 0.75, env.fogMaxOpacity, 1e-6 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: sky light, atmosphere and sun, post process, clouds" )
    try
    {
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddNumber( props, "Intensity", 2.0 );
            AddColour( props, "LightColor", 255.0f, 226.0f, 191.0f );
            CUnrealObjectProperties view( props );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "SkyLightComponent", translation, -1, scene, note ) );
            const CAssetEnvironment& env = scene.environment;
            Float32 expected[ 3 ];
            const Float32 bytes[ 3 ] = { 255.0f, 226.0f, 191.0f };
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float64 s = bytes[ c ] / 255.0;
                expected[ c ] = (Float32) ( 2.0 * ( s <= 0.04045 ? s / 12.92 : pow( ( s + 0.055 ) / 1.055, 2.4 ) ) );
            }
            ASSERT_TRUE( env.hasAmbient && Near( expected[ 0 ], env.ambientColour[ 0 ], 1e-5 ) && Near( expected[ 1 ], env.ambientColour[ 1 ], 1e-5 ) && Near( expected[ 2 ], env.ambientColour[ 2 ], 1e-5 ) );
            ASSERT_TRUE( Near( 2.0, env.ambientColour[ 0 ], 1e-5 ) && Near( 2.0, env.skyIntensity, 1e-6 ) );
            ASSERT_TRUE( env.skyKind.IsNULLOrEmpty() );
        }
        {
            // a sky light with a specified cubemap names the cubemap
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddText( props, "SourceType", "ESkyLightSourceType::SLS_SpecifiedCubemap" );
            AddText( props, "Cubemap", "/Game/Sky/Cube" );
            CUnrealObjectProperties view( props );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "SkyLightComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( "cubemap" == scene.environment.skyKind );
            const CORE::CDataNode* data = scene.environment.source.FindChild( "skyLight" );
            ASSERT_TRUE( GUCEF_NULL != data && "/Game/Sky/Cube" == data->GetAttributeValue( "cubemap" ).AsString() );
        }
        {
            // the sun of an atmosphere is the directional light with the sun flag, whichever comes first
            for ( UInt32 order=0; order<2; ++order )
            {
                CAssetScene scene;
                CORE::CDataNode counts( "counts" ), lightProps( "props" ), other( "props" ), atmosphere( "props" );
                AddNumber( other, "Intensity", 100.0 );
                AddBool( lightProps, "bAtmosphereSunLight", true );
                AddNumber( lightProps, "Intensity", 5.0 );
                Int32 otherNode = -1, sunNode = -1;
                CUnrealObjectProperties atmosphereView( atmosphere );
                const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
                CORE::CString note;
                if ( 1 == order )
                    ASSERT_TRUE( CUnrealEnvironmentConverter::Add( atmosphereView, "SkyAtmosphereComponent", translation, -1, scene, note ) );
                ConvertLight( scene, other, "DirectionalLightComponent", true, counts, otherNode );
                ConvertLight( scene, lightProps, "DirectionalLightComponent", true, counts, sunNode );
                if ( 0 == order )
                    ASSERT_TRUE( CUnrealEnvironmentConverter::Add( atmosphereView, "SkyAtmosphereComponent", translation, -1, scene, note ) );
                ASSERT_TRUE( "atmosphere" == scene.environment.skyKind );
                ASSERT_TRUE( sunNode >= 0 && otherNode >= 0 && scene.environment.sunNode == sunNode );
                ASSERT_TRUE( GUCEF_NULL != scene.environment.source.FindChild( "atmosphere" ) );
            }
        }
        {
            // without a sun flag the brightest directional light is the sun
            CAssetScene scene;
            CORE::CDataNode counts( "counts" ), dim( "props" ), bright( "props" ), atmosphere( "props" );
            AddNumber( dim, "Intensity", 1.0 );
            AddNumber( bright, "Intensity", 50.0 );
            Int32 dimNode = -1, brightNode = -1;
            ConvertLight( scene, dim, "DirectionalLightComponent", true, counts, dimNode );
            ConvertLight( scene, bright, "DirectionalLightComponent", true, counts, brightNode );
            CUnrealObjectProperties view( atmosphere );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "SkyAtmosphereComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( scene.environment.sunNode == brightNode );
        }
        {
            // post process: the unbound volume with the highest priority
            CAssetScene scene;
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            CORE::CDataNode first( "props" );
            AddBool( first, "bUnbound", true );
            CORE::CDataNode* settings = first.AddChild( "Settings" );
            AddBool( *settings, "bOverride_AutoExposureBias", true );
            AddNumber( *settings, "AutoExposureBias", 1.5 );
            AddBool( *settings, "bOverride_BloomIntensity", false );
            AddNumber( *settings, "BloomIntensity", 9.0 );
            CUnrealObjectProperties firstView( first );
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( firstView, "PostProcessVolume", translation, -1, scene, note ) );
            const CORE::CDataNode* data = scene.environment.source.FindChild( "postProcess" );
            ASSERT_TRUE( GUCEF_NULL != data && Near( 1.5, data->GetAttributeValue( "AutoExposureBias" ).AsFloat64( 0.0 ), 1e-6 ) );
            ASSERT_TRUE( GUCEF_NULL == data->GetAttribute( CORE::CString( "BloomIntensity" ) ) );
            // a volume of a higher priority replaces it, one of the same priority does not
            CORE::CDataNode higher( "props" );
            AddBool( higher, "bUnbound", true );
            AddNumber( higher, "Priority", 2.0 );
            CORE::CDataNode* higherSettings = higher.AddChild( "Settings" );
            AddBool( *higherSettings, "bOverride_AutoExposureBias", true );
            AddNumber( *higherSettings, "AutoExposureBias", -1.0 );
            CUnrealObjectProperties higherView( higher );
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( higherView, "PostProcessVolume", translation, -1, scene, note ) );
            ASSERT_TRUE( Near( -1.0, scene.environment.source.FindChild( "postProcess" )->GetAttributeValue( "AutoExposureBias" ).AsFloat64( 0.0 ), 1e-6 ) );
            ASSERT_TRUE( !CUnrealEnvironmentConverter::Add( higherView, "PostProcessVolume", translation, -1, scene, note ) && !note.IsNULLOrEmpty() );
            // a volume with bounds stays with its node
            CORE::CDataNode bounded( "props" );
            CORE::CDataNode* boundedSettings = bounded.AddChild( "Settings" );
            AddBool( *boundedSettings, "bOverride_AutoExposureBias", true );
            AddNumber( *boundedSettings, "AutoExposureBias", 3.0 );
            CUnrealObjectProperties boundedView( bounded );
            const UInt32 volumeNode = scene.AddNode( "Volume" );
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( boundedView, "PostProcessVolume", translation, (Int32) volumeNode, scene, note ) );
            const CORE::CDataNode* nodeData = scene.nodes[ volumeNode ].extras.FindChild( "postProcess" );
            ASSERT_TRUE( GUCEF_NULL != nodeData && Near( 3.0, nodeData->GetAttributeValue( "AutoExposureBias" ).AsFloat64( 0.0 ), 1e-6 ) );
            ASSERT_TRUE( Near( -1.0, scene.environment.source.FindChild( "postProcess" )->GetAttributeValue( "AutoExposureBias" ).AsFloat64( 0.0 ), 1e-6 ) );
        }
        {
            CAssetScene scene;
            CORE::CDataNode props( "props" );
            AddNumber( props, "LayerHeight", 12.0 );
            CUnrealObjectProperties view( props );
            const Float64 translation[ 3 ] = { 0.0, 0.0, 0.0 };
            CORE::CString note;
            ASSERT_TRUE( CUnrealEnvironmentConverter::Add( view, "VolumetricCloudComponent", translation, -1, scene, note ) );
            ASSERT_TRUE( GUCEF_NULL != scene.environment.source.FindChild( "clouds" ) );
            CAssetScene unknown;
            ASSERT_TRUE( !CUnrealEnvironmentConverter::Add( view, "StaticMeshComponent", translation, -1, unknown, note ) && unknown.environment.IsEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
