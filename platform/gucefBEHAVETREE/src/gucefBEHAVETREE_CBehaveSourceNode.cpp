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

#include "gucefBEHAVETREE_CBehaveSourceNode.h"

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

CBehaveSourceNode::CBehaveSourceNode( void )
    : m_className()
    , m_name()
    , m_comment()
    , m_hasPlace( false )
    , m_x( 0.0f )
    , m_y( 0.0f )
    , m_children()
    , m_conditions()
    , m_isEveryConditionRequired( true )
    , m_isInverted( false )
    , m_fields()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TBehaveSourceNodeNoLockPtr
CBehaveSourceNode::Make( const CString& className, const CString& name )
{GUCEF_TRACE;

    TBehaveSourceNodeNoLockPtr node( GUCEF_NEW CBehaveSourceNode() );
    node->m_className = className;
    node->m_name = name;
    return node;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceNode::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceNode::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveSourceNode::GetComment( void ) const
{GUCEF_TRACE;

    return m_comment;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceNode::HasPlace( void ) const
{GUCEF_TRACE;

    return m_hasPlace;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveSourceNode::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveSourceNode::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

const CBehaveSourceNode::TNodeVector&
CBehaveSourceNode::GetChildren( void ) const
{GUCEF_TRACE;

    return m_children;
}

/*-------------------------------------------------------------------------*/

const CBehaveSourceNode::TNodeVector&
CBehaveSourceNode::GetConditions( void ) const
{GUCEF_TRACE;

    return m_conditions;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceNode::IsEveryConditionRequired( void ) const
{GUCEF_TRACE;

    return m_isEveryConditionRequired;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceNode::IsInverted( void ) const
{GUCEF_TRACE;

    return m_isInverted;
}

/*-------------------------------------------------------------------------*/

const CBehaveSourceNode::TFieldVector&
CBehaveSourceNode::GetFields( void ) const
{GUCEF_TRACE;

    return m_fields;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetClassName( const CString& className )
{GUCEF_TRACE;

    m_className = className;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetComment( const CString& comment )
{GUCEF_TRACE;

    m_comment = comment;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetChildren( const TNodeVector& children )
{GUCEF_TRACE;

    m_children = children;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetEveryConditionRequired( const bool isEveryConditionRequired )
{GUCEF_TRACE;

    m_isEveryConditionRequired = isEveryConditionRequired;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetInverted( const bool isInverted )
{GUCEF_TRACE;

    m_isInverted = isInverted;
}

/*-------------------------------------------------------------------------*/

CString
CBehaveSourceNode::GetShortClassName( void ) const
{GUCEF_TRACE;

    // the type arguments of a generic class name can hold dots of their own
    CString name = m_className;
    const Int32 arguments = name.HasChar( '`', true );
    if ( arguments >= 0 )
        name = name.SubstrFromRange( 0, (UInt32) arguments );
    const Int32 separator = name.HasChar( '.', false );
    return separator < 0 ? name : name.CutChars( (UInt32) separator + 1, true );
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetPlace( const Float32 x, const Float32 y )
{GUCEF_TRACE;

    m_hasPlace = true;
    m_x = x;
    m_y = y;
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::AddChild( const TBehaveSourceNodeNoLockPtr& child )
{GUCEF_TRACE;

    if ( !child.IsNULL() )
        m_children.push_back( child );
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::AddCondition( const TBehaveSourceNodeNoLockPtr& condition )
{GUCEF_TRACE;

    if ( !condition.IsNULL() )
        m_conditions.push_back( condition );
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::SetField( const CBehaveSourceField& field )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_fields.size(); ++i )
        if ( m_fields[ i ].GetName() == field.GetName() )
        {
            m_fields[ i ] = field;
            return;
        }
    m_fields.push_back( field );
}

/*-------------------------------------------------------------------------*/

const CBehaveSourceField*
CBehaveSourceNode::FindField( const CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_fields.size(); ++i )
        if ( m_fields[ i ].GetName().Equals( name, false ) )
            return &m_fields[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceNode::HasField( const CString& name ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL != field && ( !field->GetValue().IsNULLOrEmpty() || !field->GetKeyName().IsNULLOrEmpty() || field->HasData() );
}

/*-------------------------------------------------------------------------*/

CString
CBehaveSourceNode::GetText( const CString& name, const CString& defaultValue ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL == field || field->GetValue().IsNULLOrEmpty() ? defaultValue : field->GetValue().AsString();
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveSourceNode::GetNumber( const CString& name, const Float32 defaultValue ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL == field || field->GetValue().IsNULLOrEmpty() ? defaultValue : field->GetValue().AsFloat32( defaultValue );
}

/*-------------------------------------------------------------------------*/

Int32
CBehaveSourceNode::GetInteger( const CString& name, const Int32 defaultValue ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL == field || field->GetValue().IsNULLOrEmpty() ? defaultValue : field->GetValue().AsInt32( defaultValue );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveSourceNode::GetFlag( const CString& name, const bool defaultValue ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL == field || field->GetValue().IsNULLOrEmpty() ? defaultValue : field->GetValue().AsBool( defaultValue );
}

/*-------------------------------------------------------------------------*/

CString
CBehaveSourceNode::GetKeyName( const CString& name ) const
{GUCEF_TRACE;

    const CBehaveSourceField* field = FindField( name );
    return GUCEF_NULL == field ? CString::Empty : field->GetKeyName();
}

/*-------------------------------------------------------------------------*/

void
CBehaveSourceNode::WriteParameters( CORE::CDataNode& parameters ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_fields.size(); ++i )
    {
        const CBehaveSourceField& field = m_fields[ i ];
        if ( field.HasData() )
            parameters.AddChild( field.GetData() );
        else if ( !field.GetValue().IsNULLOrEmpty() )
            parameters.SetAttribute( field.GetName(), field.GetValue() );
        if ( !field.GetKeyName().IsNULLOrEmpty() )
            parameters.SetAttribute( field.GetName() + "Key", field.GetKeyName() );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
