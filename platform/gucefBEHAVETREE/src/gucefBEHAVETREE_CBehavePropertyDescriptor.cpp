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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#include "gucefBEHAVETREE_CBehavePropertyDescriptor.h"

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

namespace {

/*-------------------------------------------------------------------------*/

/** Writes a list of texts, nothing for an empty list */
bool
WriteTexts( CORE::CDataNode& node, const CString& name, const CBehavePropertyDescriptor::TStringVector& texts )
{GUCEF_TRACE;

    if ( texts.empty() )
        return true;
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<texts.size(); ++i )
        if ( GUCEF_NULL == list->AddValueAsChild( texts[ i ] ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReadTexts( const CORE::CDataNode& node, const CString& name, CBehavePropertyDescriptor::TStringVector& texts )
{GUCEF_TRACE;

    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL != list )
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
            texts.push_back( (*i)->GetValue().AsString() );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CBehavePropertyDescriptor::CBehavePropertyDescriptor( void )
    : m_name()
    , m_valueType()
    , m_defaultValue()
    , m_minimum()
    , m_maximum()
    , m_unit()
    , m_required( false )
    , m_sourceType()
    , m_help()
    , m_choices()
    , m_choiceValues()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetValueType( void ) const
{GUCEF_TRACE;

    return m_valueType;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetValueType( const CString& value )
{GUCEF_TRACE;

    m_valueType = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetDefaultValue( void ) const
{GUCEF_TRACE;

    return m_defaultValue;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetDefaultValue( const CString& value )
{GUCEF_TRACE;

    m_defaultValue = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetMinimum( void ) const
{GUCEF_TRACE;

    return m_minimum;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetMinimum( const CString& value )
{GUCEF_TRACE;

    m_minimum = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetMaximum( void ) const
{GUCEF_TRACE;

    return m_maximum;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetMaximum( const CString& value )
{GUCEF_TRACE;

    m_maximum = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetUnit( void ) const
{GUCEF_TRACE;

    return m_unit;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetUnit( const CString& value )
{GUCEF_TRACE;

    m_unit = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehavePropertyDescriptor::IsRequired( void ) const
{GUCEF_TRACE;

    return m_required;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetRequired( const bool value )
{GUCEF_TRACE;

    m_required = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetSourceType( void ) const
{GUCEF_TRACE;

    return m_sourceType;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetSourceType( const CString& value )
{GUCEF_TRACE;

    m_sourceType = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehavePropertyDescriptor::GetHelp( void ) const
{GUCEF_TRACE;

    return m_help;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetHelp( const CString& value )
{GUCEF_TRACE;

    m_help = value;
}

/*-------------------------------------------------------------------------*/

const CBehavePropertyDescriptor::TStringVector&
CBehavePropertyDescriptor::GetChoices( void ) const
{GUCEF_TRACE;

    return m_choices;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetChoices( const TStringVector& value )
{GUCEF_TRACE;

    m_choices = value;
}

/*-------------------------------------------------------------------------*/

const CBehavePropertyDescriptor::TStringVector&
CBehavePropertyDescriptor::GetChoiceValues( void ) const
{GUCEF_TRACE;

    return m_choiceValues;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetChoiceValues( const TStringVector& value )
{GUCEF_TRACE;

    m_choiceValues = value;
}

/*-------------------------------------------------------------------------*/

CBehavePropertyDescriptor::TStringVector
CBehavePropertyDescriptor::NumberChoices( const TStringVector& assignedValues )
{GUCEF_TRACE;

    TStringVector values;
    Int32 next = 0;
    for ( size_t i=0; i<assignedValues.size(); ++i )
    {
        if ( !assignedValues[ i ].IsNULLOrEmpty() )
        {
            next = CORE::StringToInt32( assignedValues[ i ] );
            if ( CORE::Int32ToString( next ) != assignedValues[ i ] )
                return TStringVector();
        }
        values.push_back( CORE::Int32ToString( next ) );
        ++next;
    }
    return values;
}

/*-------------------------------------------------------------------------*/

void
CBehavePropertyDescriptor::SetEnumeration( const TStringVector& choices, const TStringVector& assignedValues )
{GUCEF_TRACE;

    m_valueType = "choice";
    m_choices = choices;
    m_choiceValues = NumberChoices( assignedValues );
    for ( size_t i=0; i<m_choices.size() && i<m_choiceValues.size(); ++i )
        if ( m_choices[ i ] == m_defaultValue )
        {
            m_defaultValue = m_choiceValues[ i ];
            return;
        }
}

/*-------------------------------------------------------------------------*/

bool
CBehavePropertyDescriptor::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const bool isWritten = CBehaveConfigSupport::WriteString( node, "name", m_name ) &&
         CBehaveConfigSupport::WriteString( node, "type", m_valueType ) &&
         CBehaveConfigSupport::WriteString( node, "default", m_defaultValue ) &&
         CBehaveConfigSupport::WriteString( node, "minimum", m_minimum ) &&
         CBehaveConfigSupport::WriteString( node, "maximum", m_maximum ) &&
         CBehaveConfigSupport::WriteString( node, "unit", m_unit ) &&
         CBehaveConfigSupport::WriteBool( node, "required", m_required, false ) &&
         CBehaveConfigSupport::WriteString( node, "sourceType", m_sourceType ) &&
         CBehaveConfigSupport::WriteString( node, "help", m_help );
    if ( !isWritten )
        return false;
    return WriteTexts( node, "choices", m_choices ) && WriteTexts( node, "choiceValues", m_choiceValues );
}

/*-------------------------------------------------------------------------*/

bool
CBehavePropertyDescriptor::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CBehavePropertyDescriptor parsed;
    parsed.m_name = CBehaveConfigSupport::ReadString( node, "name" );
    parsed.m_valueType = CBehaveConfigSupport::ReadString( node, "type" );
    parsed.m_defaultValue = CBehaveConfigSupport::ReadString( node, "default" );
    parsed.m_minimum = CBehaveConfigSupport::ReadString( node, "minimum" );
    parsed.m_maximum = CBehaveConfigSupport::ReadString( node, "maximum" );
    parsed.m_unit = CBehaveConfigSupport::ReadString( node, "unit" );
    parsed.m_required = CBehaveConfigSupport::ReadBool( node, "required", false );
    parsed.m_sourceType = CBehaveConfigSupport::ReadString( node, "sourceType" );
    parsed.m_help = CBehaveConfigSupport::ReadString( node, "help" );
    ReadTexts( node, "choices", parsed.m_choices );
    ReadTexts( node, "choiceValues", parsed.m_choiceValues );
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehavePropertyDescriptor::operator==( const CBehavePropertyDescriptor& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name &&
           m_valueType == other.m_valueType &&
           m_defaultValue == other.m_defaultValue &&
           m_minimum == other.m_minimum &&
           m_maximum == other.m_maximum &&
           m_unit == other.m_unit &&
           m_required == other.m_required &&
           m_sourceType == other.m_sourceType &&
           m_help == other.m_help &&
           m_choices == other.m_choices &&
           m_choiceValues == other.m_choiceValues;
}

/*-------------------------------------------------------------------------*/

bool
CBehavePropertyDescriptor::operator!=( const CBehavePropertyDescriptor& other ) const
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
