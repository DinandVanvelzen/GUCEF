/*
 *  gucefVECTORGFX: a connection of a board as it is read from its element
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

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#include "gucefVECTORGFX_CBoardElementType.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTTYPE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include "gucefVECTORGFX_CBoardConnector.h"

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

CBoardConnector::CBoardConnector( void )
    : m_id( 0 )
    , m_source()
    , m_target()
    , m_order()
    , m_routeStyle( BOARDROUTESTYLE_ELBOW )
    , m_label()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBoardConnector::FromElement( const CSceneElement& element, CBoardConnector& connector )
{GUCEF_TRACE;

    if ( element.GetTypeId() != CBoardElementType::Connector )
        return false;
    CBoardConnector read;
    read.m_id = element.GetId();
    if ( !CBoardConnectorEnd::FromValue( element.FindProperty( CSceneProperties::Source ), read.m_source ) ||
         !CBoardConnectorEnd::FromValue( element.FindProperty( CSceneProperties::Target ), read.m_target ) )
        return false;
    const CSceneValue* value = element.FindProperty( CSceneProperties::ConnectionOrder );
    if ( GUCEF_NULL != value )
        read.m_order = value->GetText();
    value = element.FindProperty( CSceneProperties::RouteStyle );
    if ( GUCEF_NULL != value )
        BoardRouteStyleFromString( value->GetText(), read.m_routeStyle );
    value = element.FindProperty( CSceneProperties::Text );
    if ( GUCEF_NULL != value )
        read.m_label = value->GetText();
    connector = read;
    return true;
}

/*-------------------------------------------------------------------------*/

CSceneElement
CBoardConnector::MakeElement( UInt64 id, const CBoardConnectorEnd& source, const CBoardConnectorEnd& target, const CORE::CString& order )
{GUCEF_TRACE;

    CSceneElement element( id, CBoardElementType::Connector );
    element.SetProperty( CSceneProperties::Source, source.ToValue() );
    element.SetProperty( CSceneProperties::Target, target.ToValue() );
    if ( !order.IsNULLOrEmpty() )
        element.SetProperty( CSceneProperties::ConnectionOrder, CSceneValue::FromText( order ) );
    return element;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
