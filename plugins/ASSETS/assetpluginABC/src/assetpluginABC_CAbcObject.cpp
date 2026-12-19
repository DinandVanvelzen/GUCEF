/*
 *  assetpluginABC: CAbcObject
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

#include "assetpluginABC_CAbcObject.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAbcObject::CAbcObject( void )
    : m_name()
    , m_fullName()
    , m_parent( -1 )
    , m_children()
    , m_metaData()
    , m_group( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAbcObject::~CAbcObject()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CAbcObject::GetName( void ) const {GUCEF_TRACE; return m_name; }
void CAbcObject::SetName( const CORE::CString& name ) {GUCEF_TRACE; m_name = name; }
const CORE::CString& CAbcObject::GetFullName( void ) const {GUCEF_TRACE; return m_fullName; }
void CAbcObject::SetFullName( const CORE::CString& fullName ) {GUCEF_TRACE; m_fullName = fullName; }
Int32 CAbcObject::GetParent( void ) const {GUCEF_TRACE; return m_parent; }
void CAbcObject::SetParent( Int32 parent ) {GUCEF_TRACE; m_parent = parent; }
const GUCEF::vector< UInt32 >& CAbcObject::GetChildren( void ) const {GUCEF_TRACE; return m_children; }
void CAbcObject::AddChild( UInt32 child ) {GUCEF_TRACE; m_children.push_back( child ); }
const CAbcMetaData& CAbcObject::GetMetaData( void ) const {GUCEF_TRACE; return m_metaData; }
CAbcMetaData& CAbcObject::GetMetaData( void ) {GUCEF_TRACE; return m_metaData; }
UInt64 CAbcObject::GetGroup( void ) const {GUCEF_TRACE; return m_group; }
void CAbcObject::SetGroup( UInt64 group ) {GUCEF_TRACE; m_group = group; }

/*-------------------------------------------------------------------------*/

CORE::CString
CAbcObject::GetSchema( void ) const
{GUCEF_TRACE;

    return m_metaData.Get( "schema" );
}

/*-------------------------------------------------------------------------*/

bool
CAbcObject::IsSchema( const char* family ) const
{GUCEF_TRACE;

    const CORE::CString schema = GetSchema();
    const size_t length = strlen( family );
    // the family name followed by the version, "_v1"
    return schema.ByteSize() > length + 1 && 0 == strncmp( schema.C_String(), family, length ) && '_' == schema.C_String()[ length ] && 'v' == schema.C_String()[ length + 1 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
