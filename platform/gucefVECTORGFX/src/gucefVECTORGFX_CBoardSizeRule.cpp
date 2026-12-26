/*
 *  gucefVECTORGFX: how the size of an element follows from its content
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

#include "gucefVECTORGFX_CBoardSizeRule.h"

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

namespace {

void
ReadSize( const CORE::CDataNode& node, const char* name, Float64& size )
{
    Float64 value = 0.0;
    if ( CORE::TryParseFloat64Invariant( DrawingReadText( node, name ), value ) && value >= 0.0 )
        size = value;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardSizeRule::CBoardSizeRule( void )
    : m_minWidth( 120.0 )
    , m_minHeight( 40.0 )
    , m_maxWidth( 320.0 )
    , m_padding( 8.0 )
    , m_titleSize( 14.0 )
    , m_textSize( 12.0 )
    , m_rowHeight( 24.0 )
    , m_fromContent( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardSizeRule::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "minWidth", CORE::Float64ToRoundTripString( m_minWidth ) );
    node.SetAttribute( "minHeight", CORE::Float64ToRoundTripString( m_minHeight ) );
    node.SetAttribute( "maxWidth", CORE::Float64ToRoundTripString( m_maxWidth ) );
    node.SetAttribute( "padding", CORE::Float64ToRoundTripString( m_padding ) );
    node.SetAttribute( "titleSize", CORE::Float64ToRoundTripString( m_titleSize ) );
    node.SetAttribute( "textSize", CORE::Float64ToRoundTripString( m_textSize ) );
    node.SetAttribute( "rowHeight", CORE::Float64ToRoundTripString( m_rowHeight ) );
    return node.SetAttribute( "fromContent", m_fromContent );
}

/*-------------------------------------------------------------------------*/

bool
CBoardSizeRule::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    ReadSize( node, "minWidth", m_minWidth );
    ReadSize( node, "minHeight", m_minHeight );
    ReadSize( node, "maxWidth", m_maxWidth );
    ReadSize( node, "padding", m_padding );
    ReadSize( node, "titleSize", m_titleSize );
    ReadSize( node, "textSize", m_textSize );
    ReadSize( node, "rowHeight", m_rowHeight );
    m_fromContent = node.GetAttributeValue( "fromContent", m_fromContent ).AsBool( m_fromContent );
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
