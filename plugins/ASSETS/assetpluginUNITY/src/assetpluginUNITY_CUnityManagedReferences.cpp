/*
 *  assetpluginUNITY: the managed references of an object of a Unity file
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

#include "assetpluginUNITY_CUnityManagedReferences.h"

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

const Int64 CUnityManagedReferences::NullId = -2;

/*-------------------------------------------------------------------------*/

CUnityManagedReferences::CUnityManagedReferences( const CORE::CDataNode& body )
    : m_objects()
    , m_ids()
{GUCEF_TRACE;

    const CORE::CDataNode* references = body.FindChild( "references" );
    if ( GUCEF_NULL == references )
        return;
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( references->FindChild( "RefIds" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        const Int64 id = GetId( items[ i ] );
        if ( id == NullId || !m_objects.insert( std::make_pair( id, items[ i ] ) ).second )
            continue;
        m_ids.push_back( id );
    }
}

/*-------------------------------------------------------------------------*/

Int64
CUnityManagedReferences::GetId( const CORE::CDataNode& mapping, const CORE::CString& member )
{GUCEF_TRACE;

    return GetId( mapping.FindChild( member ) );
}

/*-------------------------------------------------------------------------*/

Int64
CUnityManagedReferences::GetId( const CORE::CDataNode* reference )
{GUCEF_TRACE;

    return GUCEF_NULL == reference ? NullId : CUnityYamlReader::GetInt64( *reference, "rid", NullId );
}

/*-------------------------------------------------------------------------*/

bool
CUnityManagedReferences::Has( const Int64 id ) const
{GUCEF_TRACE;

    return m_objects.find( id ) != m_objects.end();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityManagedReferences::GetTypeMember( const Int64 id, const CORE::CString& member ) const
{GUCEF_TRACE;

    const TNodeMap::const_iterator i = m_objects.find( id );
    const CORE::CDataNode* type = i == m_objects.end() ? GUCEF_NULL : (*i).second->FindChild( "type" );
    return GUCEF_NULL == type ? CORE::CString::Empty : CUnityYamlReader::GetString( *type, member );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityManagedReferences::GetClassName( const Int64 id ) const
{GUCEF_TRACE;

    return GetTypeMember( id, "class" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityManagedReferences::GetNamespace( const Int64 id ) const
{GUCEF_TRACE;

    return GetTypeMember( id, "ns" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityManagedReferences::GetFullClassName( const Int64 id ) const
{GUCEF_TRACE;

    const CORE::CString space = GetNamespace( id );
    return space.IsNULLOrEmpty() ? GetClassName( id ) : space + "." + GetClassName( id );
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CUnityManagedReferences::GetData( const Int64 id ) const
{GUCEF_TRACE;

    const TNodeMap::const_iterator i = m_objects.find( id );
    return i == m_objects.end() ? GUCEF_NULL : (*i).second->FindChild( "data" );
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< Int64 >&
CUnityManagedReferences::GetIds( void ) const
{GUCEF_TRACE;

    return m_ids;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
