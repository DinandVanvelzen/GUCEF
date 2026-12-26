/*
 *  gucefVECTORGFX: a problem of a board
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

#include "gucefVECTORGFX_CBoardProblem.h"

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

CBoardProblem::CBoardProblem( void )
    : m_severity( BOARDPROBLEMSEVERITY_ERROR )
    , m_code()
    , m_text()
    , m_elementId( 0 )
    , m_portId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardProblem::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "severity", CORE::CString( BoardProblemSeverityToString( m_severity ) ) );
    DrawingWriteText( node, "code", m_code );
    DrawingWriteText( node, "text", m_text );
    if ( 0 != m_elementId )
        node.SetAttribute( "element", CSceneId::ToText( m_elementId ) );
    DrawingWriteText( node, "port", m_portId );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardProblem::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    UInt64 id = 0;
    EBoardProblemSeverity read = BOARDPROBLEMSEVERITY_ERROR;
    if ( !BoardProblemSeverityFromString( DrawingReadText( node, "severity" ), read ) ||
         ( node.IsAttribute( "element" ) && !CSceneId::FromText( DrawingReadText( node, "element" ), id ) ) )
        return false;
    m_severity = read;
    m_elementId = id;
    m_code = DrawingReadText( node, "code" );
    m_text = DrawingReadText( node, "text" );
    m_portId = DrawingReadText( node, "port" );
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
