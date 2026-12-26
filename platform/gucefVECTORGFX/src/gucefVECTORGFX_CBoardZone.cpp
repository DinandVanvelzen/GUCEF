/*
 *  gucefVECTORGFX: a zone of a node for attachments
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

#include "gucefVECTORGFX_CBoardZone.h"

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

CBoardZone::CBoardZone( void )
    : m_id()
    , m_name()
    , m_aboveTitle( false )
    , m_acceptsTypes()
    , m_capacity( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardZone::Accepts( const CORE::CString& typeId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_acceptsTypes.size(); ++i )
        if ( m_acceptsTypes[ i ] == typeId )
            return true;
    return m_acceptsTypes.empty();
}

/*-------------------------------------------------------------------------*/

bool
CBoardZone::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    DrawingWriteText( node, "name", m_name );
    node.SetAttribute( "aboveTitle", m_aboveTitle );
    node.SetAttribute( "capacity", CORE::ToString( m_capacity ) );
    return m_acceptsTypes.empty() || node.SetValuesOfChildByName( "acceptsTypes", m_acceptsTypes );
}

/*-------------------------------------------------------------------------*/

bool
CBoardZone::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( !node.IsAttribute( "id" ) )
        return false;
    m_id = DrawingReadText( node, "id" );
    m_name = DrawingReadText( node, "name" );
    m_aboveTitle = node.GetAttributeValue( "aboveTitle", false ).AsBool( false );
    m_capacity = CORE::StringToUInt32( DrawingReadText( node, "capacity" ), 0 );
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
