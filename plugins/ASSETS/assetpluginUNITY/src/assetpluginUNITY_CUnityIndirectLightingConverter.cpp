/*
 *  the converter of the scale of the indirect lighting of Unity: the reflection intensity of the scene and the HDRP indirect lighting controller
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityIndirectLightingConverter.h"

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

/** The mapping of an overridden VolumeParameter; null when the parameter is absent or not overridden */
const CORE::CDataNode*
OverriddenParameter( const CORE::CDataNode& component, const char* name )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = component.FindChild( name );
    if ( GUCEF_NULL == parameter || !CUnityYamlReader::GetBool( *parameter, "m_OverrideState", false ) )
        return GUCEF_NULL;
    return parameter;
}

/** The value of the first overridden parameter of the names; false when none is */
bool
FloatParameter( const CORE::CDataNode& component, const char* first, const char* second, Float32& value )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = OverriddenParameter( component, first );
    if ( GUCEF_NULL == parameter && GUCEF_NULL != second )
        parameter = OverriddenParameter( component, second );
    if ( GUCEF_NULL == parameter || !CUnityYamlReader::HasScalar( *parameter, "m_Value" ) )
        return false;
    value = CUnityYamlReader::GetFloat( *parameter, "m_Value", value );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnityIndirectLightingConverter::ConvertRenderSettings( const CORE::CDataNode& renderSettings, CAssetLookSettings& look )
{GUCEF_TRACE;

    if ( !CUnityYamlReader::HasScalar( renderSettings, "m_ReflectionIntensity" ) )
        return false;
    const Float32 intensity = CUnityYamlReader::GetFloat( renderSettings, "m_ReflectionIntensity", 1.0f );
    if ( fabsf( intensity - 1.0f ) < 1e-6f )
        return false;
    look.reflectionIntensity = intensity;
    look.overrides |= CAssetLookSettings::OVERRIDE_INDIRECT;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityIndirectLightingConverter::ConvertVolumeComponent( const CORE::CDataNode& component, CAssetLookSettings& look )
{GUCEF_TRACE;

    bool any = false;
    bool scaled = false;
    Float32 value = 1.0f;
    if ( FloatParameter( component, "indirectDiffuseLightingMultiplier", "indirectDiffuseIntensity", value ) )
    {
        look.indirectDiffuseIntensity = value;
        any = scaled = true;
    }
    value = 1.0f;
    if ( FloatParameter( component, "reflectionLightingMultiplier", "indirectSpecularIntensity", value ) )
    {
        look.reflectionIntensity = value;
        any = scaled = true;
    }
    value = 1.0f;
    if ( FloatParameter( component, "reflectionProbeIntensityMultiplier", GUCEF_NULL, value ) )
    {
        look.notConverted.SetAttribute( "reflectionProbeIntensityMultiplier", value );
        any = true;
    }
    const CORE::CDataNode* layers = OverriddenParameter( component, "indirectDiffuseLightingLayers" );
    if ( GUCEF_NULL != layers )
    {
        look.notConverted.SetAttribute( "indirectDiffuseLightingLayers", (UInt32) CUnityYamlReader::GetInt64( *layers, "m_Value", 0 ) );
        any = true;
    }
    layers = OverriddenParameter( component, "reflectionLightingLayers" );
    if ( GUCEF_NULL != layers )
    {
        look.notConverted.SetAttribute( "reflectionLightingLayers", (UInt32) CUnityYamlReader::GetInt64( *layers, "m_Value", 0 ) );
        any = true;
    }
    if ( scaled )
        look.overrides |= CAssetLookSettings::OVERRIDE_INDIRECT;
    return any;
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
