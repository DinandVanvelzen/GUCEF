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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBlackboard.h"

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

const CORE::CEvent CBlackboard::KeyChangedEvent = "GUCEF::BEHAVETREE::CBlackboard::KeyChangedEvent";

/*-------------------------------------------------------------------------*/

CBlackboard::CBlackboard( const CBlackboardDefinition& definition )
    : CORE::CNotifier()
    , m_definition( definition )
    , m_values()
    , m_changeCounters()
    , m_keyIndex()
{GUCEF_TRACE;

    const CBlackboardDefinition::TKeyVector& keys = m_definition.GetKeys();
    for ( size_t i=0; i<keys.size(); ++i )
    {
        CBlackboardValue value( keys[ i ].GetKeyType() );
        if ( !keys[ i ].GetInitialValue().IsNULLOrEmpty() && !value.SetFromText( keys[ i ].GetInitialValue() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Blackboard: the initial value \"" << keys[ i ].GetInitialValue() << "\" of the key \"" << keys[ i ].GetName() << "\" is not a value of its type" );
        }
        m_values.push_back( value );
        m_changeCounters.push_back( 0 );
        m_keyIndex[ keys[ i ].GetName() ] = (UInt32) i;
    }
}

/*-------------------------------------------------------------------------*/

CBlackboard::~CBlackboard()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CBlackboardDefinition&
CBlackboard::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlackboard::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_values.size();
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::FindKeyIndex( const CString& name, UInt32& index ) const
{GUCEF_TRACE;

    TKeyIndexMap::const_iterator i = m_keyIndex.find( name );
    if ( i == m_keyIndex.end() )
        return false;
    index = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

const CBlackboardKeyDefinition&
CBlackboard::GetKeyDefinition( const UInt32 index ) const
{GUCEF_TRACE;

    return m_definition.GetKeys()[ index ];
}

/*-------------------------------------------------------------------------*/

const CBlackboardValue*
CBlackboard::GetValue( const UInt32 index ) const
{GUCEF_TRACE;

    return index < m_values.size() ? &m_values[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CBlackboardValue*
CBlackboard::GetValue( const CString& name ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    return FindKeyIndex( name, index ) ? &m_values[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlackboard::GetChangeCounter( const UInt32 index ) const
{GUCEF_TRACE;

    return index < m_changeCounters.size() ? m_changeCounters[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::IsSet( const CString& name ) const
{GUCEF_TRACE;

    const CBlackboardValue* value = GetValue( name );
    return GUCEF_NULL != value && value->IsSet();
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetValue( const UInt32 index, const CBlackboardValue& value )
{GUCEF_TRACE;

    if ( index >= m_values.size() )
        return false;
    if ( value.GetKeyType() != m_values[ index ].GetKeyType() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Blackboard: the value for the key \"" << GetKeyDefinition( index ).GetName() << "\" has the wrong type" );
        return false;
    }
    if ( value == m_values[ index ] )
        return true;

    m_values[ index ] = value;
    ++m_changeCounters[ index ];

    CBlackboardKeyChangedEventData eventData( GetKeyDefinition( index ).GetName(), index, value.IsSet() );
    NotifyObservers( KeyChangedEvent, &eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetValue( const CString& name, const CBlackboardValue& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindKeyIndex( name, index ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Blackboard: the key \"" << name << "\" does not exist" );
        return false;
    }
    return SetValue( index, value );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::ClearValue( const CString& name )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindKeyIndex( name, index ) )
        return false;
    return SetValue( index, CBlackboardValue( m_values[ index ].GetKeyType() ) );
}

/*-------------------------------------------------------------------------*/

const CBlackboardValue*
CBlackboard::GetTypedValue( const CString& name, const TBlackboardKeyType first, const TBlackboardKeyType second, const TBlackboardKeyType third ) const
{GUCEF_TRACE;

    const CBlackboardValue* value = GetValue( name );
    if ( GUCEF_NULL == value || !value->IsSet() )
        return GUCEF_NULL;
    const TBlackboardKeyType keyType = value->GetKeyType();
    return ( keyType == first || keyType == second || keyType == third ) ? value : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetTypedValue( const CString& name, const TBlackboardKeyType first, const TBlackboardKeyType second, const TBlackboardKeyType third, CBlackboardValue& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( !FindKeyIndex( name, index ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Blackboard: the key \"" << name << "\" does not exist" );
        return false;
    }
    const TBlackboardKeyType keyType = m_values[ index ].GetKeyType();
    if ( keyType != first && keyType != second && keyType != third )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Blackboard: the key \"" << name << "\" has another type than the value that is written" );
        return false;
    }
    return SetValue( index, value );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetInt( const CString& name, const Int32 value )
{GUCEF_TRACE;

    UInt32 index = 0;
    CBlackboardValue newValue( FindKeyIndex( name, index ) ? m_values[ index ].GetKeyType() : BLACKBOARDKEYTYPE_INT );
    newValue.SetInt( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_INT, BLACKBOARDKEYTYPE_ENUM, BLACKBOARDKEYTYPE_INT, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetFloat( const CString& name, const Float32 value )
{GUCEF_TRACE;

    CBlackboardValue newValue( BLACKBOARDKEYTYPE_FLOAT );
    newValue.SetFloat( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_FLOAT, BLACKBOARDKEYTYPE_FLOAT, BLACKBOARDKEYTYPE_FLOAT, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetBool( const CString& name, const bool value )
{GUCEF_TRACE;

    CBlackboardValue newValue( BLACKBOARDKEYTYPE_BOOL );
    newValue.SetBool( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_BOOL, BLACKBOARDKEYTYPE_BOOL, BLACKBOARDKEYTYPE_BOOL, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetString( const CString& name, const CString& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    CBlackboardValue newValue( FindKeyIndex( name, index ) ? m_values[ index ].GetKeyType() : BLACKBOARDKEYTYPE_STRING );
    newValue.SetString( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_STRING, BLACKBOARDKEYTYPE_NAME, BLACKBOARDKEYTYPE_CLASS, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetObject( const CString& name, const UInt64 objectId )
{GUCEF_TRACE;

    CBlackboardValue newValue( BLACKBOARDKEYTYPE_OBJECT );
    newValue.SetObjectId( objectId );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_OBJECT, BLACKBOARDKEYTYPE_OBJECT, BLACKBOARDKEYTYPE_OBJECT, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetVector( const CString& name, const MATH::TFloat32Vector3D& value )
{GUCEF_TRACE;

    CBlackboardValue newValue( BLACKBOARDKEYTYPE_VECTOR );
    newValue.SetVector( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_VECTOR, BLACKBOARDKEYTYPE_VECTOR, BLACKBOARDKEYTYPE_VECTOR, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::SetRotator( const CString& name, const CBlackboardValue::TRotator& value )
{GUCEF_TRACE;

    CBlackboardValue newValue( BLACKBOARDKEYTYPE_ROTATOR );
    newValue.SetRotator( value );
    return SetTypedValue( name, BLACKBOARDKEYTYPE_ROTATOR, BLACKBOARDKEYTYPE_ROTATOR, BLACKBOARDKEYTYPE_ROTATOR, newValue );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetInt( const CString& name, Int32& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_INT, BLACKBOARDKEYTYPE_ENUM, BLACKBOARDKEYTYPE_INT );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetInt();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetFloat( const CString& name, Float32& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_FLOAT, BLACKBOARDKEYTYPE_FLOAT, BLACKBOARDKEYTYPE_FLOAT );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetFloat();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetBool( const CString& name, bool& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_BOOL, BLACKBOARDKEYTYPE_BOOL, BLACKBOARDKEYTYPE_BOOL );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetBool();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetString( const CString& name, CString& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_STRING, BLACKBOARDKEYTYPE_NAME, BLACKBOARDKEYTYPE_CLASS );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetString();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetObject( const CString& name, UInt64& objectId ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_OBJECT, BLACKBOARDKEYTYPE_OBJECT, BLACKBOARDKEYTYPE_OBJECT );
    if ( GUCEF_NULL == found )
        return false;
    objectId = found->GetObjectId();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetVector( const CString& name, MATH::TFloat32Vector3D& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_VECTOR, BLACKBOARDKEYTYPE_VECTOR, BLACKBOARDKEYTYPE_VECTOR );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetVector();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboard::GetRotator( const CString& name, CBlackboardValue::TRotator& value ) const
{GUCEF_TRACE;

    const CBlackboardValue* found = GetTypedValue( name, BLACKBOARDKEYTYPE_ROTATOR, BLACKBOARDKEYTYPE_ROTATOR, BLACKBOARDKEYTYPE_ROTATOR );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetRotator();
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboard::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CBlackboard";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
