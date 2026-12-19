/*
 *  assetpluginUNITY: the objects of a Shader Graph file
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

#include <string.h>

#include "assetpluginUNITY_CUnityShaderGraph.h"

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

CUnityShaderGraph::CUnityShaderGraph( void )
    : isSubGraph( false )
    , objects()
    , rootId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityShaderGraph::Find( const CORE::CString& objectId ) const
{GUCEF_TRACE;

    TObjectMap::const_iterator i = objects.find( objectId );
    return i == objects.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityShaderGraph::GetRoot( void ) const
{GUCEF_TRACE;

    return Find( rootId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityShaderGraph::GetTypeName( const CORE::CDataNode& object )
{GUCEF_TRACE;

    const CORE::CString type = object.GetAttributeValueOrChildValueByName( "m_Type" ).AsString();
    const char* text = type.C_String();
    const char* dot = GUCEF_NULL != text ? strrchr( text, '.' ) : GUCEF_NULL;
    return GUCEF_NULL != dot ? CORE::CString( dot + 1 ) : type;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityShaderGraph::GetId( const CORE::CDataNode& object, const CORE::CString& referenceName )
{GUCEF_TRACE;

    const CORE::CDataNode* reference = object.FindChild( referenceName );
    return GUCEF_NULL == reference ? CORE::CString::Empty : reference->GetAttributeValueOrChildValueByName( "m_Id" ).AsString();
}

/*-------------------------------------------------------------------------*/

void
CUnityShaderGraph::GetIds( const CORE::CDataNode& object, const CORE::CString& listName, CORE::CString::StringVector& ids )
{GUCEF_TRACE;

    ids.clear();
    const CORE::CDataNode* list = object.FindChild( listName );
    if ( GUCEF_NULL == list )
        return;
    for ( const CORE::CDataNode* item = list->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
        ids.push_back( item->GetAttributeValueOrChildValueByName( "m_Id" ).AsString() );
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
