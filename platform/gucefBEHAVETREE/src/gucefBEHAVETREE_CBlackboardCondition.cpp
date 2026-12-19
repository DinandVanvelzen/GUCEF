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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBlackboardCondition.h"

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

template< typename T >
static bool
Compare( const TBlackboardOperation operation, const T& value, const T& operand )
{GUCEF_TRACE;

    switch ( operation )
    {
        case BLACKBOARDOPERATION_EQUAL: return value == operand;
        case BLACKBOARDOPERATION_NOT_EQUAL: return value != operand;
        case BLACKBOARDOPERATION_LESS: return value < operand;
        case BLACKBOARDOPERATION_LESS_OR_EQUAL: return value <= operand;
        case BLACKBOARDOPERATION_GREATER: return value > operand;
        case BLACKBOARDOPERATION_GREATER_OR_EQUAL: return value >= operand;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

CBlackboardCondition::CBlackboardCondition( void )
    : m_keyName()
    , m_operation( BLACKBOARDOPERATION_SET )
    , m_intValue( 0 )
    , m_floatValue( 0.0f )
    , m_stringValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardCondition::CBlackboardCondition( const CString& keyName, const TBlackboardOperation operation )
    : m_keyName( keyName )
    , m_operation( operation )
    , m_intValue( 0 )
    , m_floatValue( 0.0f )
    , m_stringValue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardCondition::GetKeyName( void ) const
{GUCEF_TRACE;

    return m_keyName;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardCondition::SetKeyName( const CString& keyName )
{GUCEF_TRACE;

    m_keyName = keyName;
}

/*-------------------------------------------------------------------------*/

TBlackboardOperation
CBlackboardCondition::GetOperation( void ) const
{GUCEF_TRACE;

    return m_operation;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardCondition::SetOperation( const TBlackboardOperation operation )
{GUCEF_TRACE;

    m_operation = operation;
}

/*-------------------------------------------------------------------------*/

Int32
CBlackboardCondition::GetIntValue( void ) const
{GUCEF_TRACE;

    return m_intValue;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardCondition::SetIntValue( const Int32 value )
{GUCEF_TRACE;

    m_intValue = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBlackboardCondition::GetFloatValue( void ) const
{GUCEF_TRACE;

    return m_floatValue;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardCondition::SetFloatValue( const Float32 value )
{GUCEF_TRACE;

    m_floatValue = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardCondition::GetStringValue( void ) const
{GUCEF_TRACE;

    return m_stringValue;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardCondition::SetStringValue( const CString& value )
{GUCEF_TRACE;

    m_stringValue = value;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardCondition::Evaluate( const CBlackboard& blackboard ) const
{GUCEF_TRACE;

    const CBlackboardValue* value = blackboard.GetValue( m_keyName );
    if ( GUCEF_NULL == value )
        return false;

    const bool isValueSet = value->IsSet() && ( BLACKBOARDKEYTYPE_BOOL != value->GetKeyType() || value->GetBool() );
    if ( BLACKBOARDOPERATION_SET == m_operation )
        return isValueSet;
    if ( BLACKBOARDOPERATION_NOT_SET == m_operation )
        return !isValueSet;
    if ( !value->IsSet() )
        return false;

    switch ( value->GetKeyType() )
    {
        case BLACKBOARDKEYTYPE_INT:
        case BLACKBOARDKEYTYPE_ENUM:
        {
            return Compare< Int32 >( m_operation, value->GetInt(), m_intValue );
        }
        case BLACKBOARDKEYTYPE_BOOL:
        {
            return Compare< Int32 >( m_operation, value->GetBool() ? 1 : 0, m_intValue );
        }
        case BLACKBOARDKEYTYPE_FLOAT:
        {
            return Compare< Float32 >( m_operation, value->GetFloat(), m_floatValue );
        }
        case BLACKBOARDKEYTYPE_STRING:
        case BLACKBOARDKEYTYPE_NAME:
        case BLACKBOARDKEYTYPE_CLASS:
        {
            switch ( m_operation )
            {
                case BLACKBOARDOPERATION_EQUAL: return value->GetString() == m_stringValue;
                case BLACKBOARDOPERATION_NOT_EQUAL: return value->GetString() != m_stringValue;
                case BLACKBOARDOPERATION_CONTAINS: return value->GetString().HasSubstr( m_stringValue ) >= 0;
                case BLACKBOARDOPERATION_NOT_CONTAINS: return value->GetString().HasSubstr( m_stringValue ) < 0;
                default: return false;
            }
        }
        default:
        {
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardCondition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return CBehaveConfigSupport::WriteString( node, "key", m_keyName ) &&
           node.SetAttribute( "operation", CBehaveEnumNames::ToString( m_operation ) ) &&
           CBehaveConfigSupport::WriteInt32( node, "intValue", m_intValue, 0 ) &&
           CBehaveConfigSupport::WriteFloat( node, "floatValue", m_floatValue, 0.0f ) &&
           CBehaveConfigSupport::WriteString( node, "stringValue", m_stringValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardCondition::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    TBlackboardOperation operation = BLACKBOARDOPERATION_SET;
    const CString operationName = CBehaveConfigSupport::ReadString( node, "operation", "set" );
    if ( !CBehaveEnumNames::FromString( operationName, operation ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardCondition: the operation \"" << operationName << "\" is not known" );
        return false;
    }
    m_operation = operation;
    m_keyName = CBehaveConfigSupport::ReadString( node, "key" );
    m_intValue = CBehaveConfigSupport::ReadInt32( node, "intValue", 0 );
    m_floatValue = CBehaveConfigSupport::ReadFloat( node, "floatValue", 0.0f );
    m_stringValue = CBehaveConfigSupport::ReadString( node, "stringValue" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardCondition::operator==( const CBlackboardCondition& other ) const
{GUCEF_TRACE;

    return m_keyName == other.m_keyName && m_operation == other.m_operation && m_intValue == other.m_intValue &&
           m_floatValue == other.m_floatValue && m_stringValue == other.m_stringValue;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardCondition::operator!=( const CBlackboardCondition& other ) const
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
