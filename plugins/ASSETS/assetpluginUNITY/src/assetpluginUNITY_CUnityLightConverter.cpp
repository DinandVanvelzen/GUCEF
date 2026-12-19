/*
 *  converts the Light component of a Unity scene, with the additional light data of the render pipeline, into a light of the intermediate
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

#include "assetpluginUNITY_CUnityLightConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The values of m_LightUnit of HDAdditionalLightData */
const Int32 UnitLumen = 0;
const Int32 UnitCandela = 1;
const Int32 UnitLux = 2;
const Int32 UnitNits = 3;
const Int32 UnitEv100 = 4;

const char*
GetUnitName( Int32 unit )
{
    switch ( unit )
    {
        case UnitLumen: return "lumen";
        case UnitCandela: return "candela";
        case UnitLux: return "lux";
        case UnitNits: return "nits";
        case UnitEv100: return "EV100";
        default: return "unknown";
    }
}

/** The shapes of an area light of HDRP: m_AreaLightShape */
const Int32 AreaShapeRectangle = 0;
const Int32 AreaShapeTube = 1;
const Int32 AreaShapeDisc = 2;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CUnityLightConverter::HdrpLightDataScriptGuid = "7a68c43fe1f2a47cfa234b5eeaa98012";
const CORE::CString CUnityLightConverter::UrpLightDataScriptGuid = "474bcb49853aa07438625e644c072ee6";

/*-------------------------------------------------------------------------*/

CUnityPostProcessConverter::EPipeline
CUnityLightConverter::GetLightDataPipeline( const CORE::CDataNode& body )
{GUCEF_TRACE;

    const CUnityReference script = CUnityReference::Get( body, "m_Script" );
    const CORE::CString guid = script.guid.Lowercase();
    if ( !guid.IsNULLOrEmpty() )
    {
        if ( HdrpLightDataScriptGuid == guid )
            return CUnityPostProcessConverter::PIPELINE_HDRP;
        if ( UrpLightDataScriptGuid == guid )
            return CUnityPostProcessConverter::PIPELINE_URP;
    }
    const CORE::CString identifier = CUnityYamlReader::GetString( body, "m_EditorClassIdentifier" );
    if ( identifier.HasSubstr( "HDAdditionalLightData" ) >= 0 )
        return CUnityPostProcessConverter::PIPELINE_HDRP;
    if ( identifier.HasSubstr( "UniversalAdditionalLightData" ) >= 0 )
        return CUnityPostProcessConverter::PIPELINE_URP;
    return CUnityPostProcessConverter::PIPELINE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CUnityLightConverter::Convert( const CORE::CDataNode& light, const CORE::CDataNode* additionalData, CUnityPostProcessConverter::EPipeline pipeline,
                               CAssetLight& out, CORE::CString::StringVector& notes, CORE::CString& problem )
{GUCEF_TRACE;

    const Float32 pi = MATH::CTMathConstants< Float32 >::Pi();
    const Int32 type = CUnityYamlReader::GetInt32( light, "m_Type", 2 );
    const bool hdrp = GUCEF_NULL != additionalData && CUnityPostProcessConverter::PIPELINE_HDRP == GetLightDataPipeline( *additionalData );
    if ( !hdrp && CUnityPostProcessConverter::PIPELINE_HDRP == pipeline )
        notes.push_back( "the light has no HDAdditionalLightData in a scene of HDRP: its intensity is taken as unitless" );

    // the area lights: HDRP says it in its own data, the legacy lights by their type
    bool area = false;
    Int32 areaShape = AreaShapeRectangle;
    if ( hdrp )
    {
        if ( CUnityYamlReader::HasScalar( *additionalData, "m_PointlightHDType" ) )
        {
            area = 1 == CUnityYamlReader::GetInt32( *additionalData, "m_PointlightHDType", 0 );
            areaShape = CUnityYamlReader::GetInt32( *additionalData, "m_AreaLightShape", AreaShapeRectangle );
        }
        else
        if ( CUnityYamlReader::HasScalar( *additionalData, "m_LightTypeExtent" ) )
        {
            // the older data: 0 punctual, 1 rectangle, 2 tube
            const Int32 extent = CUnityYamlReader::GetInt32( *additionalData, "m_LightTypeExtent", 0 );
            area = extent > 0;
            areaShape = 2 == extent ? AreaShapeTube : AreaShapeRectangle;
        }
    }
    if ( 3 == type || 4 == type )
    {
        area = true;
        areaShape = 4 == type ? AreaShapeDisc : AreaShapeRectangle;
    }
    if ( area && AreaShapeTube == areaShape )
    {
        problem = "a tube light has no counterpart: the light is left out";
        return false;
    }

    out = CAssetLight();
    if ( area )
        out.type = LIGHTTYPE_RECT;
    else
        out.type = 1 == type ? LIGHTTYPE_DIRECTIONAL : ( 0 == type ? LIGHTTYPE_SPOT : LIGHTTYPE_POINT );

    Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    CUnityYamlReader::GetComponents( light, "m_Color", "rgba", colour );
    for ( UInt32 c=0; c<3; ++c )
        out.colour[ c ] = CUnityMaterialReader::SrgbToLinear( colour[ c ] );
    if ( CUnityYamlReader::GetBool( light, "m_UseColorTemperature", false ) )
        notes.push_back( "the colour temperature " + CORE::FloatToString( CUnityYamlReader::GetFloat( light, "m_ColorTemperature", 6570.0f ) ) + " K of the light is not applied: the colour of the light is its filter colour only" );

    // the size of the surface of an area light, in metres
    Float32 width = 0.0f;
    Float32 height = 0.0f;
    if ( area )
    {
        if ( hdrp )
        {
            width = CUnityYamlReader::GetFloat( *additionalData, "m_ShapeWidth", 0.5f );
            height = CUnityYamlReader::GetFloat( *additionalData, "m_ShapeHeight", 0.5f );
            if ( AreaShapeDisc == areaShape )
                width = height = CUnityYamlReader::GetFloat( *additionalData, "m_ShapeRadius", 0.025f ) * sqrtf( pi );
        }
        else
        {
            Float32 size[ 2 ] = { 1.0f, 1.0f };
            CUnityYamlReader::GetComponents( light, "m_AreaSize", "xy", size );
            if ( AreaShapeDisc == areaShape )
            {
                // the first member of the size is taken as the radius of a disc (not measured)
                width = height = size[ 0 ] * sqrtf( pi );
                notes.push_back( "the area size of a disc light is taken as its radius: not measured" );
            }
            else
            {
                width = size[ 0 ];
                height = size[ 1 ];
            }
        }
        if ( AreaShapeDisc == areaShape )
            notes.push_back( "a disc light is a rectangle light of the same area" );
        out.sourceWidth = width;
        out.sourceHeight = height;
    }

    // the intensity
    const Float32 native = CUnityYamlReader::GetFloat( light, "m_Intensity", 1.0f );
    if ( hdrp )
    {
        const Float32 dimmer = CUnityYamlReader::GetFloat( *additionalData, "m_LightDimmer", 1.0f );
        const Int32 unit = CUnityYamlReader::GetInt32( *additionalData, "m_LightUnit", UnitLumen );
        const bool measured = UnitLumen == unit || ( UnitLux == unit && LIGHTTYPE_DIRECTIONAL == out.type );
        if ( !measured )
            notes.push_back( CORE::CString( "the HDRP light unit " ) + GetUnitName( unit ) + " of the authored intensity " + CORE::FloatToString( CUnityYamlReader::GetFloat( *additionalData, "m_Intensity", 1.0f ) ) +
                             " is not measured: the engine value of the light, in the native unit of its type, is used" );
        // lux for a directional light, candela for a point or spot light, nits for an area light; a rectangle light of the intermediate is in candela along its normal
        out.intensity = native * dimmer * ( area ? width * height : 1.0f );
    }
    else
    {
        out.intensity = native;
        notes.push_back( "Unity's light intensity has no physical unit: it is written as the intensity of KHR_lights_punctual" );
    }

    out.range = LIGHTTYPE_DIRECTIONAL == out.type ? 0.0f : CUnityYamlReader::GetFloat( light, "m_Range", 10.0f );
    if ( hdrp && LIGHTTYPE_DIRECTIONAL != out.type && !CUnityYamlReader::GetBool( *additionalData, "m_ApplyRangeAttenuation", true ) )
        out.range = 0.0f;
    out.outerConeAngle = 0.5f * MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( CUnityYamlReader::GetFloat( light, "m_SpotAngle", 30.0f ) );
    out.innerConeAngle = CUnityYamlReader::HasScalar( light, "m_InnerSpotAngle" ) ? 0.5f * MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( CUnityYamlReader::GetFloat( light, "m_InnerSpotAngle", 0.0f ) ) : 0.0f;
    if ( hdrp && LIGHTTYPE_SPOT == out.type )
    {
        const Int32 shape = CUnityYamlReader::GetInt32( *additionalData, "m_SpotLightShape", 0 );
        if ( 1 == shape )
            notes.push_back( "a pyramid spot light is a cone spot light" );
        else
        if ( 2 == shape )
            notes.push_back( "a box spot light is a cone spot light" );
    }
    if ( hdrp && ( LIGHTTYPE_POINT == out.type || LIGHTTYPE_SPOT == out.type ) )
        out.sourceRadius = CUnityYamlReader::GetFloat( *additionalData, "m_ShapeRadius", 0.0f );

    // how the light takes part in baked lighting: 4 realtime, 1 mixed, 2 baked
    const Int32 bakeType = CUnityYamlReader::GetInt32( light, "m_Lightmapping", 4 );
    out.bakeMode = 2 == bakeType ? CAssetLight::BAKEMODE_BAKED : ( 1 == bakeType ? CAssetLight::BAKEMODE_MIXED : CAssetLight::BAKEMODE_REALTIME );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
