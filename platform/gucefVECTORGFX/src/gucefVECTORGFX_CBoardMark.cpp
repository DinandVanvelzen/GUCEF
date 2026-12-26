/*
 *  gucefVECTORGFX: a mark on an element of a board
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

#include "gucefVECTORGFX_CBoardMark.h"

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

CBoardMark::CBoardMark( void )
    : m_elementId( 0 )
    , m_typeId()
    , m_text()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardMark::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( 0 != m_elementId )
        node.SetAttribute( "element", CSceneId::ToText( m_elementId ) );
    node.SetAttribute( "type", m_typeId );
    DrawingWriteText( node, "text", m_text );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardMark::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    UInt64 id = 0;
    if ( !node.IsAttribute( "type" ) || ( node.IsAttribute( "element" ) && !CSceneId::FromText( DrawingReadText( node, "element" ), id ) ) )
        return false;
    m_elementId = id;
    m_typeId = DrawingReadText( node, "type" );
    m_text = DrawingReadText( node, "text" );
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
