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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#include "gucefBEHAVETREE_CBehaveTypeDescriptor.h"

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

CBehaveTypeDescriptor::CBehaveTypeDescriptor( void )
    : m_role()
    , m_typeName()
    , m_className()
    , m_title()
    , m_category()
    , m_help()
    , m_keywords()
    , m_origin()
    , m_properties()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetRole( void ) const
{GUCEF_TRACE;

    return m_role;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetRole( const CString& value )
{GUCEF_TRACE;

    m_role = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetTypeName( void ) const
{GUCEF_TRACE;

    return m_typeName;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetTypeName( const CString& value )
{GUCEF_TRACE;

    m_typeName = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetTitle( void ) const
{GUCEF_TRACE;

    return m_title;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetTitle( const CString& value )
{GUCEF_TRACE;

    m_title = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetCategory( void ) const
{GUCEF_TRACE;

    return m_category;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetCategory( const CString& value )
{GUCEF_TRACE;

    m_category = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetHelp( void ) const
{GUCEF_TRACE;

    return m_help;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetHelp( const CString& value )
{GUCEF_TRACE;

    m_help = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetKeywords( void ) const
{GUCEF_TRACE;

    return m_keywords;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetKeywords( const CString& value )
{GUCEF_TRACE;

    m_keywords = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveTypeDescriptor::GetOrigin( void ) const
{GUCEF_TRACE;

    return m_origin;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetOrigin( const CString& value )
{GUCEF_TRACE;

    m_origin = value;
}

/*-------------------------------------------------------------------------*/

const CBehaveTypeDescriptor::TPropertyVector&
CBehaveTypeDescriptor::GetProperties( void ) const
{GUCEF_TRACE;

    return m_properties;
}

/*-------------------------------------------------------------------------*/

void
CBehaveTypeDescriptor::SetProperty( const CBehavePropertyDescriptor& value )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_properties.size(); ++i )
    {
        if ( m_properties[ i ].GetName() == value.GetName() )
        {
            m_properties[ i ] = value;
            return;
        }
    }
    m_properties.push_back( value );
}

/*-------------------------------------------------------------------------*/

const CBehavePropertyDescriptor*
CBehaveTypeDescriptor::FindProperty( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_properties.size(); ++i )
        if ( m_properties[ i ].GetName() == name )
            return &m_properties[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeDescriptor::operator==( const CBehaveTypeDescriptor& other ) const
{GUCEF_TRACE;

    if ( m_role != other.m_role || m_typeName != other.m_typeName || m_className != other.m_className || m_title != other.m_title ||
         m_category != other.m_category || m_help != other.m_help || m_keywords != other.m_keywords || m_origin != other.m_origin ||
         m_properties.size() != other.m_properties.size() )
        return false;
    for ( size_t i=0; i<m_properties.size(); ++i )
        if ( m_properties[ i ] != other.m_properties[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeDescriptor::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const bool isWritten = CBehaveConfigSupport::WriteString( node, "role", m_role ) &&
         CBehaveConfigSupport::WriteString( node, "type", m_typeName ) &&
         CBehaveConfigSupport::WriteString( node, "class", m_className ) &&
         CBehaveConfigSupport::WriteString( node, "title", m_title ) &&
         CBehaveConfigSupport::WriteString( node, "category", m_category ) &&
         CBehaveConfigSupport::WriteString( node, "help", m_help ) &&
         CBehaveConfigSupport::WriteString( node, "keywords", m_keywords ) &&
         CBehaveConfigSupport::WriteString( node, "origin", m_origin );
    if ( !isWritten )
        return false;
    if ( !m_properties.empty() )
    {
        CORE::CDataNode* propertiesNode = node.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == propertiesNode )
            return false;
        for ( size_t i=0; i<m_properties.size(); ++i )
        {
            CORE::CDataNode* propertyNode = propertiesNode->AddChild( "property", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == propertyNode || !m_properties[ i ].Serialize( *propertyNode ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeDescriptor::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CBehaveTypeDescriptor parsed;
    parsed.m_role = CBehaveConfigSupport::ReadString( node, "role" );
    parsed.m_typeName = CBehaveConfigSupport::ReadString( node, "type" );
    parsed.m_className = CBehaveConfigSupport::ReadString( node, "class" );
    parsed.m_title = CBehaveConfigSupport::ReadString( node, "title" );
    parsed.m_category = CBehaveConfigSupport::ReadString( node, "category" );
    parsed.m_help = CBehaveConfigSupport::ReadString( node, "help" );
    parsed.m_keywords = CBehaveConfigSupport::ReadString( node, "keywords" );
    parsed.m_origin = CBehaveConfigSupport::ReadString( node, "origin" );
    const CORE::CDataNode* propertiesNode = node.FindChild( "properties" );
    if ( GUCEF_NULL != propertiesNode )
    {
        for ( CORE::CDataNode::const_iterator i = propertiesNode->ConstBegin(); i != propertiesNode->ConstEnd(); ++i )
        {
            CBehavePropertyDescriptor property;
            if ( !property.Deserialize( *(*i) ) )
                return false;
            parsed.m_properties.push_back( property );
        }
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveTypeDescriptor::operator!=( const CBehaveTypeDescriptor& other ) const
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
