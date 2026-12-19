/*
 *  assetpluginUNITY: the persistent calls of UnityEvents as event bindings of a layout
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#include "assetpluginUNITY_CUnityUiEvents.h"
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

CORE::CString
CUnityUiEvents::GetTypeNameWithoutAssembly( const CORE::CString& assemblyTypeName )
{GUCEF_TRACE;

    const Int32 comma = assemblyTypeName.HasChar( ',', true );
    const CORE::CString name = comma >= 0 ? assemblyTypeName.SubstrFromRange( 0, (UInt32) comma ) : assemblyTypeName;
    return name.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityUiEvents::QuoteArgument( const CORE::CString& argument )
{GUCEF_TRACE;

    bool quote = argument.HasChar( ',', true ) >= 0 || argument.HasChar( '"', true ) >= 0 || argument.HasChar( '\'', true ) >= 0 ||
                 argument.HasChar( '(', true ) >= 0 || argument.HasChar( ')', true ) >= 0;
    if ( !argument.IsNULLOrEmpty() && ( ' ' == argument[ 0 ] || ' ' == argument[ argument.Length() - 1 ] ) )
        quote = true;
    if ( !quote )
        return argument;
    // a text with a double quote in it is written in single quotes, and the other way round
    if ( argument.HasChar( '"', true ) < 0 )
        return "\"" + argument + "\"";
    return "'" + argument + "'";
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityUiEvents::GetBindings( const CUnityUiComponent& component    ,
                             const char* eventMember               ,
                             const CORE::CString& eventName        ,
                             CORE::CString::StringVector& bindings ,
                             CORE::CString::StringVector& notes    )
{GUCEF_TRACE;

    const CORE::CDataNode* event = component.FindMember( eventMember );
    const CORE::CDataNode* persistent = GUCEF_NULL != event ? event->FindChild( "m_PersistentCalls" ) : GUCEF_NULL;
    const CORE::CDataNode* calls = GUCEF_NULL != persistent ? persistent->FindChild( "m_Calls" ) : GUCEF_NULL;
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( calls, items );

    UInt32 noted = 0;
    for ( size_t c=0; c<items.size(); ++c )
    {
        const CORE::CDataNode& call = *items[ c ];
        const CORE::CString method = CUnityYamlReader::GetString( call, "m_MethodName" );
        if ( method.IsNULLOrEmpty() )
            continue;
        if ( 0 == CUnityYamlReader::GetInt32( call, "m_CallState", 2 ) )
        {
            notes.push_back( "the call " + method + " of " + CORE::CString( eventMember ) + " is switched off and is not bound" );
            ++noted;
            continue;
        }
        const CORE::CString typeName = GetTypeNameWithoutAssembly( CUnityYamlReader::GetString( call, "m_TargetAssemblyTypeName" ) );
        const CORE::CString handler = typeName.IsNULLOrEmpty() ? method : typeName + "." + method;

        CORE::CString arguments;
        const Int32 mode = CUnityYamlReader::GetInt32( call, "m_Mode", 1 );
        const CORE::CDataNode* values = call.FindChild( "m_Arguments" );
        if ( GUCEF_NULL != values )
        {
            if ( 3 == mode )
                arguments = CORE::Int32ToString( CUnityYamlReader::GetInt32( *values, "m_IntArgument", 0 ) );
            else
            if ( 4 == mode )
                arguments = CUnityUiNumbers::FormatFloat( CUnityYamlReader::GetFloat( *values, "m_FloatArgument", 0.0f ) );
            else
            if ( 5 == mode )
                arguments = QuoteArgument( CUnityYamlReader::GetString( *values, "m_StringArgument" ) );
            else
            if ( 6 == mode )
                arguments = CUnityYamlReader::GetBool( *values, "m_BoolArgument", false ) ? "true" : "false";
        }
        if ( 2 == mode )
        {
            notes.push_back( "the call " + method + " of " + CORE::CString( eventMember ) + " has an object argument: the binding leaves it out" );
            ++noted;
        }
        bindings.push_back( eventName + "=" + handler + "(" + arguments + ")" );
    }
    return noted;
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
