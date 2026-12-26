/*
 *  gucefVECTORGFX: an element of a scene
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

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#include "gucefVECTORGFX_CSceneElement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneElement::CSceneElement( UInt64 id, const CORE::CString& typeId )
    : m_id( id )
    , m_typeId( typeId )
    , m_typeVersion( 1 )
    , m_parentId( 0 )
    , m_order()
    , m_properties()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneElement::CSceneElement( UInt64 id, const CSceneElement& src )
    : m_id( id )
    , m_typeId( src.m_typeId )
    , m_typeVersion( src.m_typeVersion )
    , m_parentId( src.m_parentId )
    , m_order( src.m_order )
    , m_properties( src.m_properties )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneElement::~CSceneElement()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CSceneElement::GetId( void ) const
{GUCEF_TRACE;

    return m_id;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneElement::GetTypeId( void ) const
{GUCEF_TRACE;

    return m_typeId;
}

/*-------------------------------------------------------------------------*/

void
CSceneElement::SetTypeId( const CORE::CString& typeId )
{GUCEF_TRACE;

    m_typeId = typeId;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneElement::GetTypeVersion( void ) const
{GUCEF_TRACE;

    return m_typeVersion;
}

/*-------------------------------------------------------------------------*/

void
CSceneElement::SetTypeVersion( UInt32 version )
{GUCEF_TRACE;

    m_typeVersion = version;
}

/*-------------------------------------------------------------------------*/

UInt64
CSceneElement::GetParentId( void ) const
{GUCEF_TRACE;

    return m_parentId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneElement::GetOrder( void ) const
{GUCEF_TRACE;

    return m_order;
}

/*-------------------------------------------------------------------------*/

const CSceneValue*
CSceneElement::FindProperty( const CORE::CString& name ) const
{GUCEF_TRACE;

    TScenePropertyMap::const_iterator i = m_properties.find( name );
    return i == m_properties.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

const TScenePropertyMap&
CSceneElement::GetProperties( void ) const
{GUCEF_TRACE;

    return m_properties;
}

/*-------------------------------------------------------------------------*/

void
CSceneElement::SetProperty( const CORE::CString& name, const CSceneValue& value )
{GUCEF_TRACE;

    if ( SCENEVALUETYPE_NONE == value.GetType() )
        m_properties.erase( name );
    else
        m_properties[ name ] = value;

    if ( name == CSceneProperties::Order )
    {
        m_order = value.GetText();
    }
    else
    if ( name == CSceneProperties::Parent )
    {
        m_parentId = 0;
        CSceneId::FromText( value.GetText(), m_parentId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneElement::GetPosition( Float64& x, Float64& y ) const
{GUCEF_TRACE;

    const CSceneValue* value = FindProperty( CSceneProperties::Position );
    return GUCEF_NULL != value && value->GetPair( x, y );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
