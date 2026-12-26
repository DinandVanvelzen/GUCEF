/*
 *  gucefVECTORGFX: a value of a property of an element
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

#include "gucefVECTORGFX_CSceneValue.h"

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

CSceneValue::CSceneValue( void )
    : m_type( SCENEVALUETYPE_NONE )
    , m_boolean( false )
    , m_x( 0.0 )
    , m_y( 0.0 )
    , m_text()
    , m_node()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneValue::~CSceneValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneValue
CSceneValue::FromBoolean( bool value )
{GUCEF_TRACE;

    CSceneValue result;
    result.m_type = SCENEVALUETYPE_BOOLEAN;
    result.m_boolean = value;
    return result;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CSceneValue::FromNumber( Float64 value )
{GUCEF_TRACE;

    CSceneValue result;
    result.m_type = SCENEVALUETYPE_NUMBER;
    result.m_x = value;
    return result;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CSceneValue::FromText( const CORE::CString& value )
{GUCEF_TRACE;

    CSceneValue result;
    result.m_type = SCENEVALUETYPE_TEXT;
    result.m_text = value;
    return result;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CSceneValue::FromPair( Float64 x, Float64 y )
{GUCEF_TRACE;

    CSceneValue result;
    result.m_type = SCENEVALUETYPE_PAIR;
    result.m_x = x;
    result.m_y = y;
    return result;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CSceneValue::FromNode( const CORE::CDataNode& value )
{GUCEF_TRACE;

    CSceneValue result;
    result.m_type = SCENEVALUETYPE_NODE;
    result.m_node.push_back( value );
    // the name belongs to the property that holds the value
    result.m_node[ 0 ].SetName( CORE::CString::Empty );
    return result;
}

/*-------------------------------------------------------------------------*/

ESceneValueType
CSceneValue::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::GetBoolean( bool defaultValue ) const
{GUCEF_TRACE;

    return SCENEVALUETYPE_BOOLEAN == m_type ? m_boolean : defaultValue;
}

/*-------------------------------------------------------------------------*/

Float64
CSceneValue::GetNumber( Float64 defaultValue ) const
{GUCEF_TRACE;

    return SCENEVALUETYPE_NUMBER == m_type ? m_x : defaultValue;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneValue::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::GetPair( Float64& x, Float64& y ) const
{GUCEF_TRACE;

    if ( SCENEVALUETYPE_PAIR != m_type )
        return false;
    x = m_x;
    y = m_y;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CSceneValue::GetNode( void ) const
{GUCEF_TRACE;

    return m_node.empty() ? GUCEF_NULL : &m_node[ 0 ];
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneValue::ToText( void ) const
{GUCEF_TRACE;

    switch ( m_type )
    {
        case SCENEVALUETYPE_BOOLEAN:    return m_boolean ? "true" : "false";
        case SCENEVALUETYPE_NUMBER:     return CORE::Float64ToRoundTripString( m_x );
        case SCENEVALUETYPE_TEXT:       return m_text;
        case SCENEVALUETYPE_PAIR:       return CORE::Float64ToRoundTripString( m_x ) + ' ' + CORE::Float64ToRoundTripString( m_y );
        default:                        return CORE::CString();
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::Parse( ESceneValueType type, const CORE::CString& text, CSceneValue& value )
{GUCEF_TRACE;

    switch ( type )
    {
        case SCENEVALUETYPE_NONE:
        {
            value = CSceneValue();
            return true;
        }
        case SCENEVALUETYPE_BOOLEAN:
        {
            if ( text != "true" && text != "false" )
                return false;
            value = FromBoolean( text == "true" );
            return true;
        }
        case SCENEVALUETYPE_NUMBER:
        {
            Float64 number = 0.0;
            if ( !CORE::TryParseFloat64Invariant( text, number ) )
                return false;
            value = FromNumber( number );
            return true;
        }
        case SCENEVALUETYPE_TEXT:
        {
            value = FromText( text );
            return true;
        }
        case SCENEVALUETYPE_PAIR:
        {
            const CORE::CString::StringVector parts = text.ParseElements( ' ', false );
            Float64 x = 0.0;
            Float64 y = 0.0;
            if ( 2 != parts.size() || !CORE::TryParseFloat64Invariant( parts[ 0 ], x ) || !CORE::TryParseFloat64Invariant( parts[ 1 ], y ) )
                return false;
            value = FromPair( x, y );
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::IsValid( void ) const
{GUCEF_TRACE;

    if ( SCENEVALUETYPE_NUMBER != m_type && SCENEVALUETYPE_PAIR != m_type )
        return true;
    // the difference of a number that is not finite with itself is not 0
    return 0.0 == m_x - m_x && 0.0 == m_y - m_y;
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::operator==( const CSceneValue& other ) const
{GUCEF_TRACE;

    if ( m_type != other.m_type )
        return false;
    switch ( m_type )
    {
        case SCENEVALUETYPE_BOOLEAN:    return m_boolean == other.m_boolean;
        case SCENEVALUETYPE_NUMBER:     return m_x == other.m_x;
        case SCENEVALUETYPE_TEXT:       return m_text == other.m_text;
        case SCENEVALUETYPE_PAIR:       return m_x == other.m_x && m_y == other.m_y;
        case SCENEVALUETYPE_NODE:       return m_node[ 0 ] == other.m_node[ 0 ];
        default:                        return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneValue::operator!=( const CSceneValue& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
