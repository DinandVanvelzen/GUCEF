/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#include "gucefDEVICECONTROL_CDeviceBackendSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDeviceBackendSettings::ClassTypeName = "GUCEF::DEVICECONTROL::CDeviceBackendSettings";
const CORE::CString CDeviceBackendSettings::NodeName = "DeviceBackend";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceBackendSettings::CDeviceBackendSettings( void )
    : CORE::CIConfigurable()
    , backendType()
    , name()
    , settingsVersion( 1 )
    , enabled( true )
    , settings( "Settings", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendSettings::CDeviceBackendSettings( const CDeviceBackendSettings& src )
    : CORE::CIConfigurable( src )
    , backendType( src.backendType )
    , name( src.name )
    , settingsVersion( src.settingsVersion )
    , enabled( src.enabled )
    , settings( src.settings )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendSettings::~CDeviceBackendSettings()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendSettings&
CDeviceBackendSettings::operator=( const CDeviceBackendSettings& src )
{GUCEF_TRACE;
    if ( &src != this )
    {
        backendType = src.backendType;
        name = src.name;
        settingsVersion = src.settingsVersion;
        enabled = src.enabled;
        settings = src.settings;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceBackendSettings::GetSetting( const CORE::CString& settingName, const CORE::CString& defaultValue ) const
{GUCEF_TRACE;
    const CORE::CVariant& value = settings.GetAttributeValue( settingName );
    if ( value.IsNULLOrEmpty() )
        return defaultValue;
    return value.AsString( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CDeviceBackendSettings::GetSettingAsUInt32( const CORE::CString& settingName, UInt32 defaultValue ) const
{GUCEF_TRACE;
    const CORE::CVariant& value = settings.GetAttributeValue( settingName );
    if ( value.IsNULLOrEmpty() )
        return defaultValue;
    return value.AsUInt32( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendSettings::IsNameValid( void ) const
{GUCEF_TRACE;
    if ( name.IsNULLOrEmpty() )
        return false;
    const char* text = name.C_String();
    for ( UInt32 i=0; '\0' != text[ i ]; ++i )
    {
        char c = text[ i ];
        bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c;
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;
    config.SetName( NodeName );
    config.SetNodeType( GUCEF_DATATYPE_OBJECT );
    config.SetAttribute( "type", backendType );
    config.SetAttribute( "name", name );
    config.SetAttribute( "settingsVersion", settingsVersion );
    config.SetAttribute( "enabled", enabled );
    CORE::CDataNode settingsNode( settings );
    settingsNode.SetName( "Settings" );
    config.DelChild( "Settings" );
    config.AddChild( settingsNode );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;
    backendType = config.GetAttributeValue( "type" ).AsString( backendType, true );
    name = config.GetAttributeValue( "name" ).AsString( name, true );
    settingsVersion = config.GetAttributeValue( "settingsVersion" ).AsUInt32( settingsVersion, true );
    enabled = config.GetAttributeValue( "enabled" ).AsBool( enabled, true );
    const CORE::CDataNode* settingsNode = config.FindChild( "Settings" );
    if ( GUCEF_NULL != settingsNode )
        settings = *settingsNode;
    return !backendType.IsNULLOrEmpty() && IsNameValid();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDeviceBackendSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;
    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
