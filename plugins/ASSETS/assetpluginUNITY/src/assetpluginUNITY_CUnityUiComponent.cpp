/*
 *  assetpluginUNITY: a UI component of a node of a scene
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

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityUiComponent.h"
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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiComponent::CUnityUiComponent( void )
    : kind( UNITYUI_UNKNOWN )
    , typeName()
    , scriptName()
    , fileId( 0 )
    , properties( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityUiComponent::Read( const CORE::CDataNode& entry )
{GUCEF_TRACE;

    properties = entry.FindChild( "properties" );
    if ( GUCEF_NULL == properties )
        return false;

    typeName = entry.GetAttributeValueOrChildValueByName( "type" ).AsString();
    fileId = 0;
    CUnityYamlReader::ParseInt64( entry.GetAttributeValueOrChildValueByName( "fileId" ).AsString(), fileId );

    kind = UNITYUI_UNKNOWN;
    scriptName = CORE::CString::Empty;
    if ( "MonoBehaviour" != typeName )
    {
        kind = CUnityUiScriptTable::FromClassName( typeName );
        return true;
    }

    // a script: by its GUID, else by the class name the editor wrote with it, else by the file name of the script
    const CUnityReference script = CUnityReference::Get( *properties, "m_Script" );
    if ( !script.guid.IsNULLOrEmpty() )
        kind = CUnityUiScriptTable::FromScriptGuid( script.guid );
    const CORE::CString identifier = CUnityYamlReader::GetString( *properties, "m_EditorClassIdentifier" );
    if ( !identifier.IsNULLOrEmpty() )
    {
        const Int32 separator = identifier.HasSubstr( "::", true );
        scriptName = separator >= 0 ? identifier.SubstrFromRange( (UInt32) separator + 2, identifier.Length() ) : identifier;
        if ( UNITYUI_UNKNOWN == kind )
            kind = CUnityUiScriptTable::FromEditorClassIdentifier( identifier );
    }
    if ( UNITYUI_UNKNOWN == kind )
    {
        const CORE::CString path = entry.GetAttributeValueOrChildValueByName( "script" ).AsString();
        if ( !path.IsNULLOrEmpty() )
        {
            const CORE::CString stem = ASSETCONVERTER::CVfsPaths::StemOf( path );
            if ( scriptName.IsNULLOrEmpty() )
                scriptName = stem;
            kind = CUnityUiScriptTable::FromClassName( stem );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiComponent::IsEnabled( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties || CUnityYamlReader::GetBool( *properties, "m_Enabled", true );
}

/*-------------------------------------------------------------------------*/

Float32
CUnityUiComponent::GetFloat( const char* name, Float32 defaultValue ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? defaultValue : CUnityYamlReader::GetFloat( *properties, name, defaultValue );
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiComponent::GetInt( const char* name, Int32 defaultValue ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? defaultValue : CUnityYamlReader::GetInt32( *properties, name, defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiComponent::GetBool( const char* name, bool defaultValue ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? defaultValue : CUnityYamlReader::GetBool( *properties, name, defaultValue );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiComponent::GetString( const char* name ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? CORE::CString::Empty : CUnityYamlReader::GetString( *properties, name );
}

/*-------------------------------------------------------------------------*/

CUnityReference
CUnityUiComponent::GetReference( const char* name ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? CUnityReference() : CUnityReference::Get( *properties, name );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityUiComponent::FindMember( const char* name ) const
{GUCEF_TRACE;

    return GUCEF_NULL == properties ? GUCEF_NULL : properties->FindChild( name );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiComponent::GetComponents( const char* name, const char* components, Float32* values ) const
{GUCEF_TRACE;

    return GUCEF_NULL != properties && CUnityYamlReader::GetComponents( *properties, name, components, values );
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
