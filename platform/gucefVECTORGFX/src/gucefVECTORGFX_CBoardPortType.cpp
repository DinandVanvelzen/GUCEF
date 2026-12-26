/*
 *  gucefVECTORGFX: a type of the ports of a board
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

#include "gucefVECTORGFX_CBoardPortType.h"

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

CBoardPortType::CBoardPortType( void )
    : m_id()
    , m_name()
    , m_colour()
    , m_shape( "circle" )
    , m_ordered( false )
    , m_orderLabelNearSource( false )
    , m_acceptsTypes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardPortType::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    DrawingWriteText( node, "name", m_name );
    DrawingWriteText( node, "colour", m_colour );
    DrawingWriteText( node, "shape", m_shape );
    node.SetAttribute( "ordered", m_ordered );
    node.SetAttribute( "orderLabelNearSource", m_orderLabelNearSource );
    return m_acceptsTypes.empty() || node.SetValuesOfChildByName( "acceptsTypes", m_acceptsTypes );
}

/*-------------------------------------------------------------------------*/

bool
CBoardPortType::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( !node.IsAttribute( "id" ) )
        return false;
    m_id = DrawingReadText( node, "id" );
    m_name = DrawingReadText( node, "name" );
    m_colour = DrawingReadText( node, "colour" );
    m_shape = DrawingReadText( node, "shape", "circle" );
    m_ordered = node.GetAttributeValue( "ordered", false ).AsBool( false );
    m_orderLabelNearSource = node.GetAttributeValue( "orderLabelNearSource", false ).AsBool( false );
    node.GetValuesOfChildByName( "acceptsTypes", m_acceptsTypes );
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
