/*
 *  gucefVECTORGFX: the order of the connections of a port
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

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEORDERKEY_H
#include "gucefVECTORGFX_CSceneOrderKey.h"
#define GUCEF_VECTORGFX_CSCENEORDERKEY_H
#endif /* GUCEF_VECTORGFX_CSCENEORDERKEY_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include "gucefVECTORGFX_CBoardConnectionOrder.h"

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

/** The connections with a key at the output port of the connector, in their order, and the place of the connector */
bool
GetSiblings( const CSceneDocument& document, UInt64 connectorId, TBoardConnectorVector& siblings, size_t& place )
{
    siblings.clear();
    const CSceneElement* element = document.FindElement( connectorId );
    CBoardConnector connector;
    if ( GUCEF_NULL == element || !CBoardConnector::FromElement( *element, connector ) || connector.GetOrder().IsNULLOrEmpty() || 0 == connector.GetSource().GetElementId() )
        return false;
    TBoardConnectorVector all;
    CBoardGraphQuery( document ).GetConnections( connector.GetSource().GetElementId(), BOARDDIRECTION_OUTPUT, connector.GetSource().GetPortId(), all );
    for ( size_t i=0; i<all.size(); ++i )
    {
        if ( all[ i ].GetOrder().IsNULLOrEmpty() || all[ i ].GetSource().GetElementId() != connector.GetSource().GetElementId() || all[ i ].GetSource().GetPortId() != connector.GetSource().GetPortId() )
            continue;
        if ( all[ i ].GetId() == connectorId )
            place = siblings.size();
        siblings.push_back( all[ i ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

UInt32
CBoardConnectionOrder::GetNumber( const CSceneDocument& document, UInt64 connectorId )
{GUCEF_TRACE;

    TBoardConnectorVector siblings;
    size_t place = 0;
    if ( !GetSiblings( document, connectorId, siblings, place ) || siblings.size() < 2 )
        return 0;
    return (UInt32) place + 1;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectionOrder::MakeMoveTo( const CSceneDocument& document, UInt64 connectorId, UInt32 number, CSceneOperation& batch )
{GUCEF_TRACE;

    TBoardConnectorVector siblings;
    size_t place = 0;
    if ( 0 == number || !GetSiblings( document, connectorId, siblings, place ) )
        return false;
    size_t wanted = number - 1;
    if ( wanted >= siblings.size() )
        wanted = siblings.size() - 1;
    if ( wanted == place )
        return false;
    siblings.erase( siblings.begin() + place );
    const CORE::CString before = wanted > 0 ? siblings[ wanted - 1 ].GetOrder() : CORE::CString();
    const CORE::CString after = wanted < siblings.size() ? siblings[ wanted ].GetOrder() : CORE::CString();
    const CORE::CString key = CSceneOrderKey::Between( before, after );
    batch.GetOperations().push_back( CSceneOperation::MakeSet( connectorId, CSceneProperties::ConnectionOrder, CSceneValue::FromText( key ) ) );

    // two authors can have made equal keys: there is no place between those, so the later ones move up
    CORE::CString last = key;
    for ( size_t i=wanted; i<siblings.size() && CSceneOrderKey::Compare( last, 0, siblings[ i ].GetOrder(), 0 ) >= 0; ++i )
    {
        last = CSceneOrderKey::Between( last, CORE::CString() );
        batch.GetOperations().push_back( CSceneOperation::MakeSet( siblings[ i ].GetId(), CSceneProperties::ConnectionOrder, CSceneValue::FromText( last ) ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardConnectionOrder::MakeKeyForNew( const CSceneDocument& document, UInt64 elementId, const CORE::CString& portId )
{GUCEF_TRACE;

    TBoardConnectorVector connections;
    CBoardGraphQuery( document ).GetConnections( elementId, BOARDDIRECTION_OUTPUT, portId, connections );
    CORE::CString last;
    for ( size_t i=0; i<connections.size(); ++i )
        if ( CSceneOrderKey::Compare( last, 0, connections[ i ].GetOrder(), 0 ) < 0 )
            last = connections[ i ].GetOrder();
    return CSceneOrderKey::Between( last, CORE::CString() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
