/*
 *  gucefVECTORGFX: a port of a type of nodes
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_DRAWINGIO_H
#include "gucefVECTORGFX_DrawingIo.h"
#define GUCEF_VECTORGFX_DRAWINGIO_H
#endif /* GUCEF_VECTORGFX_DRAWINGIO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CBoardPort.h"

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

CBoardPort::CBoardPort( void )
    : m_id()
    , m_name()
    , m_direction( BOARDDIRECTION_INPUT )
    , m_typeId()
    , m_side( BOARDSIDE_AUTO )
    , m_capacity( 0 )
    , m_required( false )
    , m_zoneId()
    , m_fromProperty()
    , m_tooltip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

EBoardSide
CBoardPort::GetSide( void ) const
{GUCEF_TRACE;

    if ( BOARDSIDE_AUTO != m_side )
        return m_side;
    return BOARDDIRECTION_INPUT == m_direction ? BOARDSIDE_LEFT : BOARDSIDE_RIGHT;
}

/*-------------------------------------------------------------------------*/

bool
CBoardPort::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    DrawingWriteText( node, "name", m_name );
    node.SetAttribute( "direction", CORE::CString( BoardDirectionToString( m_direction ) ) );
    DrawingWriteText( node, "type", m_typeId );
    node.SetAttribute( "side", CORE::CString( BoardSideToString( m_side ) ) );
    node.SetAttribute( "capacity", CORE::ToString( m_capacity ) );
    node.SetAttribute( "required", m_required );
    DrawingWriteText( node, "zone", m_zoneId );
    DrawingWriteText( node, "fromProperty", m_fromProperty );
    DrawingWriteText( node, "tooltip", m_tooltip );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardPort::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CBoardPort read;
    read.m_id = DrawingReadText( node, "id" );
    if ( read.m_id.IsNULLOrEmpty() || !BoardDirectionFromString( DrawingReadText( node, "direction", "input" ), read.m_direction ) ||
         !BoardSideFromString( DrawingReadText( node, "side", "auto" ), read.m_side ) )
        return false;
    read.m_name = DrawingReadText( node, "name" );
    read.m_typeId = DrawingReadText( node, "type" );
    read.m_capacity = CORE::StringToUInt32( DrawingReadText( node, "capacity" ), 0 );
    read.m_required = node.GetAttributeValue( "required", false ).AsBool( false );
    read.m_zoneId = DrawingReadText( node, "zone" );
    read.m_fromProperty = DrawingReadText( node, "fromProperty" );
    read.m_tooltip = DrawingReadText( node, "tooltip" );
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
