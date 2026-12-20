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

#include "gucefBEHAVETREE_CBehaveViewNode.h"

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

CBehaveViewNode::CBehaveViewNode( void )
    : m_path()
    , m_type()
    , m_name()
    , m_className()
    , m_x( 0.0f )
    , m_y( 0.0f )
    , m_folded( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNode::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetPath( const CString& value )
{GUCEF_TRACE;

    m_path = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNode::GetNodeTypeName( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetNodeTypeName( const CString& value )
{GUCEF_TRACE;

    m_type = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNode::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNode::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNode::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetX( const Float32 value )
{GUCEF_TRACE;

    m_x = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNode::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetY( const Float32 value )
{GUCEF_TRACE;

    m_y = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNode::IsFolded( void ) const
{GUCEF_TRACE;

    return m_folded;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNode::SetFolded( const bool value )
{GUCEF_TRACE;

    m_folded = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNode::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return CBehaveConfigSupport::WriteString( node, "path", m_path ) &&
           CBehaveConfigSupport::WriteString( node, "type", m_type ) &&
           CBehaveConfigSupport::WriteString( node, "name", m_name ) &&
           CBehaveConfigSupport::WriteString( node, "class", m_className ) &&
           CBehaveConfigSupport::WriteFloat( node, "x", m_x, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "y", m_y, 0.0f ) &&
           CBehaveConfigSupport::WriteBool( node, "folded", m_folded, false );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNode::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_path = CBehaveConfigSupport::ReadString( node, "path" );
    m_type = CBehaveConfigSupport::ReadString( node, "type" );
    m_name = CBehaveConfigSupport::ReadString( node, "name" );
    m_className = CBehaveConfigSupport::ReadString( node, "class" );
    m_x = CBehaveConfigSupport::ReadFloat( node, "x", 0.0f );
    m_y = CBehaveConfigSupport::ReadFloat( node, "y", 0.0f );
    m_folded = CBehaveConfigSupport::ReadBool( node, "folded", false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNode::operator==( const CBehaveViewNode& other ) const
{GUCEF_TRACE;

    return m_path == other.m_path &&
           m_type == other.m_type &&
           m_name == other.m_name &&
           m_className == other.m_className &&
           m_x == other.m_x &&
           m_y == other.m_y &&
           m_folded == other.m_folded;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNode::operator!=( const CBehaveViewNode& other ) const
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
