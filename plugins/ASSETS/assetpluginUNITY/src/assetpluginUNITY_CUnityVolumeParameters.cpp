/*
 *  reads the parameters of a Unity volume component: the VolumeParameters of the render pipelines and the ParameterOverrides of Post Processing v2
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#include "assetpluginUNITY_CUnityMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMATERIALREADER_H ? */

#include "assetpluginUNITY_CUnityVolumeParameters.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The name of the member that holds the value of a parameter mapping: 'm_Value' (render pipelines) or 'value' (Post Processing v2); empty when there is none */
CORE::CString
ValueKey( const CORE::CDataNode& parameter )
{
    if ( CUnityYamlReader::HasScalar( parameter, "m_Value" ) || GUCEF_NULL != parameter.FindChild( "m_Value" ) )
        return "m_Value";
    if ( CUnityYamlReader::HasScalar( parameter, "value" ) || GUCEF_NULL != parameter.FindChild( "value" ) )
        return "value";
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityVolumeParameters::FindParameter( const CORE::CDataNode& component, const CORE::CString& name )
{GUCEF_TRACE;

    return component.FindChild( name );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::Has( const CORE::CDataNode& component, const CORE::CString& name )
{GUCEF_TRACE;

    return GUCEF_NULL != FindParameter( component, name ) || CUnityYamlReader::HasScalar( component, name );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::IsOverridden( const CORE::CDataNode& component, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return CUnityYamlReader::HasScalar( component, name );
    if ( CUnityYamlReader::HasScalar( *parameter, "m_OverrideState" ) )
        return CUnityYamlReader::GetBool( *parameter, "m_OverrideState", false );
    return CUnityYamlReader::GetBool( *parameter, "overrideState", false );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::IsAnyOverridden( const CORE::CDataNode& component, const char* const* names )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *names; ++names )
        if ( IsOverridden( component, *names ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::IsActive( const CORE::CDataNode& component )
{GUCEF_TRACE;

    if ( !CUnityYamlReader::GetBool( component, "active", true ) )
        return false;
    // Post Processing v2 stores the switch of a settings class as the parameter 'enabled'
    const CORE::CDataNode* enabled = FindParameter( component, "enabled" );
    if ( GUCEF_NULL != enabled && !CUnityYamlReader::GetBool( *enabled, "value", true ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CUnityVolumeParameters::GetFloat( const CORE::CDataNode& component, const CORE::CString& name, Float32 defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return CUnityYamlReader::GetFloat( component, name, defaultValue );
    const CORE::CString key = ValueKey( *parameter );
    return key.IsNULLOrEmpty() ? defaultValue : CUnityYamlReader::GetFloat( *parameter, key, defaultValue );
}

/*-------------------------------------------------------------------------*/

Int32
CUnityVolumeParameters::GetInt( const CORE::CDataNode& component, const CORE::CString& name, Int32 defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return CUnityYamlReader::GetInt32( component, name, defaultValue );
    const CORE::CString key = ValueKey( *parameter );
    return key.IsNULLOrEmpty() ? defaultValue : CUnityYamlReader::GetInt32( *parameter, key, defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::GetBool( const CORE::CDataNode& component, const CORE::CString& name, bool defaultValue )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return CUnityYamlReader::GetBool( component, name, defaultValue );
    const CORE::CString key = ValueKey( *parameter );
    return key.IsNULLOrEmpty() ? defaultValue : CUnityYamlReader::GetBool( *parameter, key, defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::GetVector( const CORE::CDataNode& component, const CORE::CString& name, const char* components, Float32* values )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return false;
    const CORE::CString key = ValueKey( *parameter );
    if ( key.IsNULLOrEmpty() )
        return false;
    return CUnityYamlReader::GetComponents( *parameter, key, components, values );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeParameters::GetLinearColour( const CORE::CDataNode& component, const CORE::CString& name, Float32* rgb )
{GUCEF_TRACE;

    Float32 colour[ 4 ] = { rgb[ 0 ], rgb[ 1 ], rgb[ 2 ], 1.0f };
    if ( !GetVector( component, name, "rgba", colour ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
        rgb[ c ] = CUnityMaterialReader::SrgbToLinear( colour[ c ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CUnityReference
CUnityVolumeParameters::GetReference( const CORE::CDataNode& component, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* parameter = FindParameter( component, name );
    if ( GUCEF_NULL == parameter )
        return CUnityReference();
    const CORE::CString key = ValueKey( *parameter );
    return key.IsNULLOrEmpty() ? CUnityReference() : CUnityReference::Get( *parameter, key );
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
