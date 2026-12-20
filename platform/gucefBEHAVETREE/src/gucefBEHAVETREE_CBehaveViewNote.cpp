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

#include "gucefBEHAVETREE_CBehaveViewNote.h"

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

CBehaveViewNote::CBehaveViewNote( void )
    : m_path()
    , m_type()
    , m_name()
    , m_className()
    , m_text()
    , m_x( 0.0f )
    , m_y( 0.0f )
    , m_width( 0.0f )
    , m_height( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNote::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetPath( const CString& value )
{GUCEF_TRACE;

    m_path = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNote::GetNodeTypeName( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetNodeTypeName( const CString& value )
{GUCEF_TRACE;

    m_type = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNote::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetName( const CString& value )
{GUCEF_TRACE;

    m_name = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNote::GetClassName( void ) const
{GUCEF_TRACE;

    return m_className;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetClassName( const CString& value )
{GUCEF_TRACE;

    m_className = value;
}

/*-------------------------------------------------------------------------*/

const CString&
CBehaveViewNote::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetText( const CString& value )
{GUCEF_TRACE;

    m_text = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNote::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetX( const Float32 value )
{GUCEF_TRACE;

    m_x = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNote::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetY( const Float32 value )
{GUCEF_TRACE;

    m_y = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNote::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetWidth( const Float32 value )
{GUCEF_TRACE;

    m_width = value;
}

/*-------------------------------------------------------------------------*/

Float32
CBehaveViewNote::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

void
CBehaveViewNote::SetHeight( const Float32 value )
{GUCEF_TRACE;

    m_height = value;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNote::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    return CBehaveConfigSupport::WriteString( node, "path", m_path ) &&
           CBehaveConfigSupport::WriteString( node, "type", m_type ) &&
           CBehaveConfigSupport::WriteString( node, "name", m_name ) &&
           CBehaveConfigSupport::WriteString( node, "class", m_className ) &&
           CBehaveConfigSupport::WriteString( node, "text", m_text ) &&
           CBehaveConfigSupport::WriteFloat( node, "x", m_x, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "y", m_y, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "width", m_width, 0.0f ) &&
           CBehaveConfigSupport::WriteFloat( node, "height", m_height, 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNote::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_path = CBehaveConfigSupport::ReadString( node, "path" );
    m_type = CBehaveConfigSupport::ReadString( node, "type" );
    m_name = CBehaveConfigSupport::ReadString( node, "name" );
    m_className = CBehaveConfigSupport::ReadString( node, "class" );
    m_text = CBehaveConfigSupport::ReadString( node, "text" );
    m_x = CBehaveConfigSupport::ReadFloat( node, "x", 0.0f );
    m_y = CBehaveConfigSupport::ReadFloat( node, "y", 0.0f );
    m_width = CBehaveConfigSupport::ReadFloat( node, "width", 0.0f );
    m_height = CBehaveConfigSupport::ReadFloat( node, "height", 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNote::operator==( const CBehaveViewNote& other ) const
{GUCEF_TRACE;

    return m_path == other.m_path &&
           m_type == other.m_type &&
           m_name == other.m_name &&
           m_className == other.m_className &&
           m_text == other.m_text &&
           m_x == other.m_x &&
           m_y == other.m_y &&
           m_width == other.m_width &&
           m_height == other.m_height;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveViewNote::operator!=( const CBehaveViewNote& other ) const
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
