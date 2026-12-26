/*
 *  gucefVECTORGFX: makes connections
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#include "gucefVECTORGFX_CBoardController.h"
#define GUCEF_VECTORGFX_CBOARDCONTROLLER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTROLLER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#include "gucefVECTORGFX_CBoardInputEvent.h"
#define GUCEF_VECTORGFX_CBOARDINPUTEVENT_H
#endif /* GUCEF_VECTORGFX_CBOARDINPUTEVENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#include "gucefVECTORGFX_CBoardChangeOutcome.h"
#define GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H
#endif /* GUCEF_VECTORGFX_CBOARDCHANGEOUTCOME_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#include "gucefVECTORGFX_CBoardCommands.h"
#define GUCEF_VECTORGFX_CBOARDCOMMANDS_H
#endif /* GUCEF_VECTORGFX_CBOARDCOMMANDS_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#include "gucefVECTORGFX_CBoardConnectionRequest.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONREQUEST_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#include "gucefVECTORGFX_CBoardConnectorRoute.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTORROUTE_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEHITTESTER_H
#include "gucefVECTORGFX_CSceneHitTester.h"
#define GUCEF_VECTORGFX_CSCENEHITTESTER_H
#endif /* GUCEF_VECTORGFX_CSCENEHITTESTER_H ? */

#include "gucefVECTORGFX_CBoardConnectTool.h"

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

const CORE::CString CBoardConnectTool::ToolId = "connect";

/*-------------------------------------------------------------------------*/

CBoardConnectTool::CBoardConnectTool( void )
    : CIBoardTool()
    , m_isActive( false )
    , m_byKeyboard( false )
    , m_fixedEnd()
    , m_fixedIsSource( true )
    , m_connectorId( 0 )
    , m_allowed()
    , m_chosen( 0 )
    , m_starts()
    , m_start( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardConnectTool::~CBoardConnectTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardConnectTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::IsBusy( void ) const
{GUCEF_TRACE;

    return m_isActive;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::GetChosenEnd( CBoardConnectorEnd& end ) const
{GUCEF_TRACE;

    if ( !m_isActive || !m_byKeyboard || m_chosen >= m_allowed.size() )
        return false;
    end = m_allowed[ m_chosen ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoardConnectTool::Reset( CBoardController& controller )
{GUCEF_TRACE;

    m_isActive = false;
    m_allowed.clear();
    m_starts.clear();
    controller.ClearPreview();
}

/*-------------------------------------------------------------------------*/

void
CBoardConnectTool::OnDeactivate( CBoardController& controller )
{GUCEF_TRACE;

    Reset( controller );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::Start( CBoardController& controller, const CBoardConnectorEnd& fixedEnd, bool fixedIsSource, UInt64 connectorId )
{GUCEF_TRACE;

    m_fixedEnd = fixedEnd;
    m_fixedIsSource = fixedIsSource;
    m_connectorId = connectorId;
    m_chosen = 0;
    controller.GetAllowedEnds( fixedEnd, fixedIsSource, connectorId, m_allowed );
    m_isActive = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBoardConnectTool::Show( CBoardController& controller, const CBoardConnectorEnd& freeEnd )
{GUCEF_TRACE;

    CBoardConnector connector;
    const CSceneElement* element = controller.GetContext().GetDocument()->FindElement( m_connectorId );
    if ( GUCEF_NULL != element )
        CBoardConnector::FromElement( *element, connector );
    connector.SetSource( m_fixedIsSource ? m_fixedEnd : freeEnd );
    connector.SetTarget( m_fixedIsSource ? freeEnd : m_fixedEnd );
    CBoardConnectorRoute route;
    const bool hasRoute = CBoardRouteCache::MakeRoute( controller.GetContext(), controller.GetMeasure(), connector, route );
    controller.SetPreviewRoute( hasRoute ? &route : GUCEF_NULL, m_allowed );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::FindAllowed( const CBoardController& controller, const CBoardPlace& place, CBoardConnectorEnd& end ) const
{GUCEF_TRACE;

    if ( 0 == place.GetElementId() || BOARDPLACEKIND_EMPTY == place.GetKind() || BOARDPLACEKIND_CONNECTOR == place.GetKind() )
        return false;
    // the port under the pointer, or else the first that fits of the node
    const CSceneDocument& document = *controller.GetContext().GetDocument();
    const UInt64 nodeId = controller.GetContext().GetNodeId( document, place.GetElementId() );
    bool found = false;
    for ( size_t i=0; i<m_allowed.size(); ++i )
    {
        if ( m_allowed[ i ].GetElementId() == place.GetElementId() && m_allowed[ i ].GetPortId() == place.GetPortId() )
        {
            end = m_allowed[ i ];
            return true;
        }
        if ( !found && BOARDPLACEKIND_PORT != place.GetKind() && controller.GetContext().GetNodeId( document, m_allowed[ i ].GetElementId() ) == nodeId )
        {
            end = m_allowed[ i ];
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
CBoardConnectTool::Finish( CBoardController& controller, const CBoardConnectorEnd& freeEnd )
{GUCEF_TRACE;

    CSceneOperation batch;
    const bool made = 0 != m_connectorId ? CBoardCommands::MakeReconnect( controller, m_connectorId, !m_fixedIsSource, freeEnd, batch ) :
                                           CBoardCommands::MakeConnect( controller, m_fixedIsSource ? m_fixedEnd : freeEnd, m_fixedIsSource ? freeEnd : m_fixedEnd, batch );
    const bool isNew = 0 == m_connectorId;
    Reset( controller );
    CBoardChangeOutcome outcome;
    if ( !made )
        return;
    if ( isNew )
        controller.ProposeAndSelect( batch, outcome );
    else
        controller.Propose( batch, outcome );
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::StartKeyboard( CBoardController& controller, UInt64 elementId )
{GUCEF_TRACE;

    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = context.GetDocument()->FindElement( elementId );
    if ( GUCEF_NULL == element )
        return false;
    m_starts.clear();
    m_start = 0;
    CBoardConnector connector;
    if ( CBoardConnector::FromElement( *element, connector ) )
    {
        Start( controller, connector.GetSource(), true, elementId );
    }
    else
    {
        TBoardPortVector ports;
        context.GetType( *element ).GetPorts( *element, ports );
        for ( size_t i=0; i<ports.size(); ++i )
            if ( BOARDDIRECTION_OUTPUT == ports[ i ].GetDirection() )
                m_starts.push_back( CBoardConnectorEnd::AtPort( elementId, ports[ i ].GetId() ) );
        if ( ports.empty() && !context.IsAttachment( *element ) )
            m_starts.push_back( CBoardConnectorEnd::AtPort( elementId, CORE::CString() ) );
        if ( m_starts.empty() )
            return false;
        Start( controller, m_starts[ 0 ], true, 0 );
    }
    m_byKeyboard = true;
    CBoardConnectorEnd end;
    if ( GetChosenEnd( end ) )
    {
        Show( controller, end );
    }
    else
    if ( m_starts.size() < 2 )
    {
        controller.SetMessage( "There is nothing that this can be connected to" );
        Reset( controller );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardConnectTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    CBoardPlace place;
    CBoardConnectorEnd end;
    switch ( event.GetType() )
    {
        case BOARDINPUTEVENTTYPE_POINTER_DOWN:
        {
            if ( BOARDPOINTERBUTTON_LEFT != event.GetButton() || !controller.HitTest( event.GetX(), event.GetY(), place ) )
                return m_isActive;
            if ( m_isActive && m_byKeyboard )
            {
                if ( FindAllowed( controller, place, end ) )
                    Finish( controller, end );
                else
                    Reset( controller );
                return true;
            }
            const CSceneElement* element = controller.GetContext().GetDocument()->FindElement( place.GetElementId() );
            if ( GUCEF_NULL == element || BOARDPLACEKIND_EMPTY == place.GetKind() )
                return false;
            m_byKeyboard = false;
            CBoardConnector connector;
            if ( BOARDPLACEKIND_CONNECTOR_END == place.GetKind() && CBoardConnector::FromElement( *element, connector ) )
                return Start( controller, place.IsSourceEnd() ? connector.GetTarget() : connector.GetSource(), !place.IsSourceEnd(), place.GetElementId() );
            if ( BOARDPLACEKIND_PORT == place.GetKind() )
            {
                CBoardPort port;
                if ( !controller.GetContext().FindPort( *controller.GetContext().GetDocument(), place.GetElementId(), place.GetPortId(), port ) )
                    return false;
                return Start( controller, CBoardConnectorEnd::AtPort( place.GetElementId(), place.GetPortId() ), BOARDDIRECTION_OUTPUT == port.GetDirection(), 0 );
            }
            if ( BOARDPLACEKIND_ELEMENT != place.GetKind() )
                return false;
            // with this tool a shape is connected from anywhere, and a node from its first output
            TBoardPortVector ports;
            controller.GetContext().GetType( *element ).GetPorts( *element, ports );
            if ( ports.empty() )
                return Start( controller, CBoardConnectorEnd::AtPort( place.GetElementId(), CORE::CString() ), true, 0 );
            for ( size_t i=0; i<ports.size(); ++i )
                if ( BOARDDIRECTION_OUTPUT == ports[ i ].GetDirection() )
                    return Start( controller, CBoardConnectorEnd::AtPort( place.GetElementId(), ports[ i ].GetId() ), true, 0 );
            return false;
        }
        case BOARDINPUTEVENTTYPE_POINTER_MOVE:
        {
            if ( !m_isActive )
                return false;
            if ( m_byKeyboard )
                return true;
            controller.HitTest( event.GetX(), event.GetY(), place );
            if ( !FindAllowed( controller, place, end ) )
                end = CBoardConnectorEnd::AtPoint( place.GetX(), place.GetY() );
            Show( controller, end );
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_UP:
        {
            if ( !m_isActive )
                return false;
            if ( m_byKeyboard )
                return true;
            controller.HitTest( event.GetX(), event.GetY(), place );
            if ( FindAllowed( controller, place, end ) )
            {
                Finish( controller, end );
                return true;
            }
            if ( BOARDPLACEKIND_EMPTY == place.GetKind() && 0 == m_connectorId )
            {
                const CBoardConnectorEnd fixedEnd = m_fixedEnd;
                const bool fixedIsSource = m_fixedIsSource;
                Reset( controller );
                if ( controller.GetContext().GetRights().CanCreate() )
                    controller.RequestSearch( place, fixedEnd, fixedIsSource );
                return true;
            }
            // why it is not allowed
            const CSceneElement* element = controller.GetContext().GetDocument()->FindElement( place.GetElementId() );
            if ( GUCEF_NULL != element && !CBoardContext::IsConnector( *element ) && controller.GetContext().GetNodeId( *controller.GetContext().GetDocument(), place.GetElementId() ) != controller.GetContext().GetNodeId( *controller.GetContext().GetDocument(), m_fixedEnd.GetElementId() ) )
            {
                CBoardConnectorEnd wished = CBoardConnectorEnd::AtPort( place.GetElementId(), place.GetPortId() );
                TBoardPortVector ports;
                controller.GetContext().GetType( *element ).GetPorts( *element, ports );
                for ( size_t i=0; i<ports.size() && wished.GetPortId().IsNULLOrEmpty(); ++i )
                    if ( ( BOARDDIRECTION_INPUT == ports[ i ].GetDirection() ) == m_fixedIsSource )
                        wished.SetPortId( ports[ i ].GetId() );
                CBoardConnectionRequest request;
                request.SetSource( m_fixedIsSource ? m_fixedEnd : wished );
                request.SetTarget( m_fixedIsSource ? wished : m_fixedEnd );
                request.SetReplacedConnectorId( m_connectorId );
                controller.SetMessage( controller.CheckConnection( request ).GetText() );
            }
            Reset( controller );
            return true;
        }
        case BOARDINPUTEVENTTYPE_CANCEL:
        {
            if ( !m_isActive )
                return false;
            Reset( controller );
            return true;
        }
        case BOARDINPUTEVENTTYPE_KEY_DOWN:
        {
            if ( !m_isActive )
                return ( event.GetKey() == "L" || event.GetKey() == "T" ) && !event.IsControlDown() && StartKeyboard( controller, controller.GetView().GetSelection().GetPrimary() );
            if ( event.GetKey() == "Escape" )
            {
                Reset( controller );
                return true;
            }
            if ( !m_byKeyboard )
                return false;
            if ( event.GetKey() == "Enter" )
            {
                if ( GetChosenEnd( end ) )
                    Finish( controller, end );
                return true;
            }
            const bool next = event.GetKey() == "Down" || ( event.GetKey() == "Tab" && !event.IsShiftDown() );
            const bool previous = event.GetKey() == "Up" || ( event.GetKey() == "Tab" && event.IsShiftDown() );
            if ( ( next || previous ) && !m_allowed.empty() )
                m_chosen = ( m_chosen + ( next ? 1 : m_allowed.size() - 1 ) ) % m_allowed.size();
            if ( ( event.GetKey() == "Left" || event.GetKey() == "Right" ) && m_starts.size() > 1 )
            {
                m_start = ( m_start + ( event.GetKey() == "Right" ? 1 : m_starts.size() - 1 ) ) % m_starts.size();
                const CBoardConnectorEnd start = m_starts[ m_start ];
                Start( controller, start, true, 0 );
            }
            if ( GetChosenEnd( end ) )
            {
                Show( controller, end );
                CSceneRect bounds;
                if ( controller.GetMeasure().GetBounds( controller.GetContext(), end.GetElementId(), bounds ) )
                    controller.GetView().GetViewport().Reveal( bounds, 24.0 );
            }
            else
            {
                controller.SetPreviewRoute( GUCEF_NULL, m_allowed );
            }
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
