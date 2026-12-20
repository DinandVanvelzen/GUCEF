/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#include "gucefBEHAVETREE_CBlackboardValue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlackboardValue::CBlackboardValue( void )
    : m_keyType( BLACKBOARDKEYTYPE_OBJECT )
    , m_isSet( false )
    , m_int( 0 )
    , m_float( 0.0f )
    , m_bool( false )
    , m_string()
    , m_objectId( 0 )
    , m_vector()
    , m_rotator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardValue::CBlackboardValue( const TBlackboardKeyType keyType )
    : m_keyType( keyType )
    , m_isSet( false )
    , m_int( 0 )
    , m_float( 0.0f )
    , m_bool( false )
    , m_string()
    , m_objectId( 0 )
    , m_vector()
    , m_rotator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TBlackboardKeyType
CBlackboardValue::GetKeyType( void ) const
{GUCEF_TRACE;

    return m_keyType;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardValue::IsSet( void ) const
{GUCEF_TRACE;

    return m_isSet;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::Clear( void )
{GUCEF_TRACE;

    m_isSet = false;
    m_int = 0;
    m_float = 0.0f;
    m_bool = false;
    m_string.Clear();
    m_objectId = 0;
    m_vector = MATH::TFloat32Vector3D();
    m_rotator = TRotator();
}

/*-------------------------------------------------------------------------*/

Int32
CBlackboardValue::GetInt( void ) const
{GUCEF_TRACE;

    return m_int;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetInt( const Int32 value )
{GUCEF_TRACE;

    m_int = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

Float32
CBlackboardValue::GetFloat( void ) const
{GUCEF_TRACE;

    return m_float;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetFloat( const Float32 value )
{GUCEF_TRACE;

    m_float = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardValue::GetBool( void ) const
{GUCEF_TRACE;

    return m_bool;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetBool( const bool value )
{GUCEF_TRACE;

    m_bool = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardValue::GetString( void ) const
{GUCEF_TRACE;

    return m_string;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetString( const CString& value )
{GUCEF_TRACE;

    m_string = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

UInt64
CBlackboardValue::GetObjectId( void ) const
{GUCEF_TRACE;

    return m_objectId;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetObjectId( const UInt64 objectId )
{GUCEF_TRACE;

    m_objectId = objectId;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Vector3D&
CBlackboardValue::GetVector( void ) const
{GUCEF_TRACE;

    return m_vector;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetVector( const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    m_vector = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

const CBlackboardValue::TRotator&
CBlackboardValue::GetRotator( void ) const
{GUCEF_TRACE;

    return m_rotator;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardValue::SetRotator( const TRotator& value )
{GUCEF_TRACE;

    m_rotator = value;
    m_isSet = true;
}

/*-------------------------------------------------------------------------*/

static bool
IsNumber( const CString& text, const bool isFractionAllowed )
{GUCEF_TRACE;

    bool hasDigit = false;
    const char* data = text.C_String();
    const UInt32 length = text.ByteSize() - 1;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = data[ i ];
        if ( c >= '0' && c <= '9' )
        {
            hasDigit = true;
            continue;
        }
        const bool isSign = '-' == c || '+' == c;
        if ( isSign && ( 0 == i || 'e' == data[ i-1 ] || 'E' == data[ i-1 ] ) )
            continue;
        if ( isFractionAllowed && ( '.' == c || ( hasDigit && ( 'e' == c || 'E' == c ) ) ) )
            continue;
        return false;
    }
    return hasDigit;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardValue::SetFromText( const CString& text )
{GUCEF_TRACE;

    const CString trimmed = text.CompactRepeatingChar( ' ' ).Trim( true ).Trim( false );
    switch ( m_keyType )
    {
        case BLACKBOARDKEYTYPE_INT:
        case BLACKBOARDKEYTYPE_ENUM:
        {
            if ( !IsNumber( trimmed, false ) )
                return false;
            SetInt( CORE::StringToInt32( trimmed ) );
            return true;
        }
        case BLACKBOARDKEYTYPE_FLOAT:
        {
            if ( !IsNumber( trimmed, true ) )
                return false;
            SetFloat( CORE::StringToFloat( trimmed ) );
            return true;
        }
        case BLACKBOARDKEYTYPE_BOOL:
        {
            const CString lowerText = trimmed.Lowercase();
            if ( lowerText != "true" && lowerText != "false" && lowerText != "1" && lowerText != "0" )
                return false;
            SetBool( lowerText == "true" || lowerText == "1" );
            return true;
        }
        case BLACKBOARDKEYTYPE_STRING:
        case BLACKBOARDKEYTYPE_NAME:
        case BLACKBOARDKEYTYPE_CLASS:
        {
            SetString( text );
            return true;
        }
        case BLACKBOARDKEYTYPE_OBJECT:
        {
            if ( !IsNumber( trimmed, false ) || trimmed.HasSubstr( "-" ) >= 0 )
                return false;
            SetObjectId( CORE::StringToUInt64( trimmed ) );
            return true;
        }
        case BLACKBOARDKEYTYPE_VECTOR:
        case BLACKBOARDKEYTYPE_ROTATOR:
        {
            const CString::StringVector parts = trimmed.ReplaceChar( ',', ' ' ).CompactRepeatingChar( ' ' ).ParseElements( ' ', false );
            if ( 3 != parts.size() || !IsNumber( parts[ 0 ], true ) || !IsNumber( parts[ 1 ], true ) || !IsNumber( parts[ 2 ], true ) )
                return false;
            const Float32 x = CORE::StringToFloat( parts[ 0 ] );
            const Float32 y = CORE::StringToFloat( parts[ 1 ] );
            const Float32 z = CORE::StringToFloat( parts[ 2 ] );
            if ( BLACKBOARDKEYTYPE_VECTOR == m_keyType )
                SetVector( MATH::TFloat32Vector3D( x, y, z ) );
            else
                SetRotator( TRotator::YawPitchRoll( MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( x ) ), MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( y ) ), MATH::CTRadian< Float32 >( MATH::CTDegree< Float32 >( z ) ) ) );
            return true;
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CString
CBlackboardValue::ToText( void ) const
{GUCEF_TRACE;

    if ( !m_isSet )
        return CString();
    switch ( m_keyType )
    {
        case BLACKBOARDKEYTYPE_INT:
        case BLACKBOARDKEYTYPE_ENUM: return CORE::Int32ToString( m_int );
        case BLACKBOARDKEYTYPE_FLOAT: return CORE::FloatToString( m_float );
        case BLACKBOARDKEYTYPE_BOOL: return CORE::BoolToString( m_bool );
        case BLACKBOARDKEYTYPE_OBJECT: return CORE::UInt64ToString( m_objectId );
        case BLACKBOARDKEYTYPE_VECTOR: return CORE::FloatToString( m_vector.x ) + "," + CORE::FloatToString( m_vector.y ) + "," + CORE::FloatToString( m_vector.z );
        case BLACKBOARDKEYTYPE_ROTATOR: return CORE::FloatToString( m_rotator.first.GetDegrees() ) + "," + CORE::FloatToString( m_rotator.second.GetDegrees() ) + "," + CORE::FloatToString( m_rotator.third.GetDegrees() );
        default: return m_string;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardValue::operator==( const CBlackboardValue& other ) const
{GUCEF_TRACE;

    if ( m_keyType != other.m_keyType || m_isSet != other.m_isSet )
        return false;
    if ( !m_isSet )
        return true;

    switch ( m_keyType )
    {
        case BLACKBOARDKEYTYPE_OBJECT: return m_objectId == other.m_objectId;
        case BLACKBOARDKEYTYPE_ENUM:
        case BLACKBOARDKEYTYPE_INT: return m_int == other.m_int;
        case BLACKBOARDKEYTYPE_FLOAT: return m_float == other.m_float;
        case BLACKBOARDKEYTYPE_BOOL: return m_bool == other.m_bool;
        case BLACKBOARDKEYTYPE_CLASS:
        case BLACKBOARDKEYTYPE_STRING:
        case BLACKBOARDKEYTYPE_NAME: return m_string == other.m_string;
        case BLACKBOARDKEYTYPE_VECTOR: return m_vector == other.m_vector;
        case BLACKBOARDKEYTYPE_ROTATOR: return m_rotator.first.GetValue() == other.m_rotator.first.GetValue() &&
                                                m_rotator.second.GetValue() == other.m_rotator.second.GetValue() &&
                                                m_rotator.third.GetValue() == other.m_rotator.third.GetValue() &&
                                                m_rotator.order == other.m_rotator.order && m_rotator.frame == other.m_rotator.frame;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardValue::operator!=( const CBlackboardValue& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
