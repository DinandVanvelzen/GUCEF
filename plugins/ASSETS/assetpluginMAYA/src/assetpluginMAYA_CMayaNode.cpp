/*
 *  assetpluginMAYA: CMayaNode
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

#include "assetpluginMAYA_CMayaNode.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaNode::CMayaNode( void )
    : m_type()
    , m_name()
    , m_parent()
    , m_path()
    , m_shared( false )
    , m_attributes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaNode::CMayaNode( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent )
    : m_type( type )
    , m_name( name )
    , m_parent( parent )
    , m_path()
    , m_shared( false )
    , m_attributes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaNode::~CMayaNode()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString& CMayaNode::GetType( void ) const {GUCEF_TRACE; return m_type; }
void CMayaNode::SetType( const CORE::CString& type ) {GUCEF_TRACE; m_type = type; }
const CORE::CString& CMayaNode::GetName( void ) const {GUCEF_TRACE; return m_name; }
void CMayaNode::SetName( const CORE::CString& name ) {GUCEF_TRACE; m_name = name; }
const CORE::CString& CMayaNode::GetParentName( void ) const {GUCEF_TRACE; return m_parent; }
void CMayaNode::SetParentName( const CORE::CString& parent ) {GUCEF_TRACE; m_parent = parent; }
const CORE::CString& CMayaNode::GetPath( void ) const {GUCEF_TRACE; return m_path; }
void CMayaNode::SetPath( const CORE::CString& path ) {GUCEF_TRACE; m_path = path; }
bool CMayaNode::IsShared( void ) const {GUCEF_TRACE; return m_shared; }
void CMayaNode::SetShared( bool shared ) {GUCEF_TRACE; m_shared = shared; }
const CMayaNode::TAttributeMap& CMayaNode::GetAttributes( void ) const {GUCEF_TRACE; return m_attributes; }

/*-------------------------------------------------------------------------*/

CMayaAttribute&
CMayaNode::GetOrAddAttribute( const CORE::CString& key )
{GUCEF_TRACE;

    return m_attributes[ key ];
}

/*-------------------------------------------------------------------------*/

const CMayaAttribute*
CMayaNode::FindAttribute( const CORE::CString& key ) const
{GUCEF_TRACE;

    TAttributeMap::const_iterator found = m_attributes.find( key );
    return found != m_attributes.end() ? &(*found).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float64
CMayaNode::GetNumber( const CORE::CString& key, Float64 fallback ) const
{GUCEF_TRACE;

    const CMayaAttribute* attribute = FindAttribute( key );
    return GUCEF_NULL != attribute ? attribute->GetNumber( 0, 0, fallback ) : fallback;
}

/*-------------------------------------------------------------------------*/

bool
CMayaNode::GetVector( const CORE::CString& key, UInt32 element, UInt32 count, Float64* out ) const
{GUCEF_TRACE;

    const CMayaAttribute* attribute = FindAttribute( key );
    if ( GUCEF_NULL == attribute || element >= attribute->GetElementCount() || attribute->GetComponentCount() < count )
        return false;
    for ( UInt32 c=0; c<count; ++c )
        out[ c ] = attribute->GetNumber( element, c, out[ c ] );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMayaNode::GetString( const CORE::CString& key, const CORE::CString& fallback ) const
{GUCEF_TRACE;

    const CMayaAttribute* attribute = FindAttribute( key );
    return GUCEF_NULL != attribute && !attribute->GetStrings().empty() ? attribute->GetStrings()[ 0 ] : fallback;
}

/*-------------------------------------------------------------------------*/

bool
CMayaNode::GetBool( const CORE::CString& key, bool fallback ) const
{GUCEF_TRACE;

    return 0.0 != GetNumber( key, fallback ? 1.0 : 0.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
