/*
 *  gucefVECTORGFX: an end of a connector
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

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CBoardConnectorEnd.h"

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

CBoardConnectorEnd::CBoardConnectorEnd( void )
    : m_elementId( 0 )
    , m_portId()
    , m_side( BOARDSIDE_AUTO )
    , m_x( 0.0 )
    , m_y( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardConnectorEnd
CBoardConnectorEnd::AtPort( UInt64 elementId, const CORE::CString& portId )
{GUCEF_TRACE;

    CBoardConnectorEnd end;
    end.m_elementId = elementId;
    end.m_portId = portId;
    return end;
}

/*-------------------------------------------------------------------------*/

CBoardConnectorEnd
CBoardConnectorEnd::AtPoint( Float64 x, Float64 y )
{GUCEF_TRACE;

    CBoardConnectorEnd end;
    end.m_x = x;
    end.m_y = y;
    return end;
}

/*-------------------------------------------------------------------------*/

CSceneValue
CBoardConnectorEnd::ToValue( void ) const
{GUCEF_TRACE;

    CORE::CDataNode node;
    Serialize( node );
    return CSceneValue::FromNode( node );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorEnd::FromValue( const CSceneValue* value, CBoardConnectorEnd& end )
{GUCEF_TRACE;

    return GUCEF_NULL != value && GUCEF_NULL != value->GetNode() && end.Deserialize( *value->GetNode() );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorEnd::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( 0 == m_elementId )
    {
        return node.SetAttribute( "x", CORE::Float64ToRoundTripString( m_x ) ) &&
               node.SetAttribute( "y", CORE::Float64ToRoundTripString( m_y ) );
    }
    node.SetAttribute( "element", CSceneId::ToText( m_elementId ) );
    if ( !m_portId.IsNULLOrEmpty() )
        return node.SetAttribute( "port", m_portId );
    return node.SetAttribute( "side", CORE::CString( BoardSideToString( m_side ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorEnd::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CBoardConnectorEnd read;
    if ( node.IsAttribute( "element" ) )
    {
        if ( !CSceneId::FromText( DrawingReadText( node, "element" ), read.m_elementId ) || 0 == read.m_elementId )
            return false;
        read.m_portId = DrawingReadText( node, "port" );
        if ( !BoardSideFromString( DrawingReadText( node, "side", "auto" ), read.m_side ) )
            return false;
    }
    else
    if ( !CORE::TryParseFloat64Invariant( DrawingReadText( node, "x" ), read.m_x ) || !CORE::TryParseFloat64Invariant( DrawingReadText( node, "y" ), read.m_y ) )
    {
        return false;
    }
    *this = read;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectorEnd::operator==( const CBoardConnectorEnd& other ) const
{GUCEF_TRACE;

    return m_elementId == other.m_elementId && m_portId == other.m_portId && m_side == other.m_side && m_x == other.m_x && m_y == other.m_y;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
