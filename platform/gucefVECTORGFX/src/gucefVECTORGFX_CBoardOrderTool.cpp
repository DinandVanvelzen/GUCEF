/*
 *  gucefVECTORGFX: changes the order of connections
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#include "gucefVECTORGFX_CBoardConnectionOrder.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#include <math.h>

#include "gucefVECTORGFX_CBoardOrderTool.h"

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

const CORE::CString CBoardOrderTool::ToolId = "order";

/*-------------------------------------------------------------------------*/

CBoardOrderTool::CBoardOrderTool( void )
    : CIBoardTool()
    , m_connectorId( 0 )
    , m_startX( 0.0 )
    , m_startY( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardOrderTool::~CBoardOrderTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardOrderTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardOrderTool::IsBusy( void ) const
{GUCEF_TRACE;

    return 0 != m_connectorId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardOrderTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    CBoardPlace place;
    switch ( event.GetType() )
    {
        case BOARDINPUTEVENTTYPE_POINTER_DOWN:
        {
            if ( BOARDPOINTERBUTTON_LEFT != event.GetButton() || !controller.HitTest( event.GetX(), event.GetY(), place ) || BOARDPLACEKIND_ORDER_LABEL != place.GetKind() )
                return false;
            m_connectorId = place.GetElementId();
            m_startX = event.GetX();
            m_startY = event.GetY();
            controller.GetView().GetSelection().Set( place.GetElementId() );
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_MOVE:
        {
            if ( 0 == m_connectorId )
                return false;
            const Float64 zoom = controller.GetView().GetViewport().GetZoom();
            const Float64 size = 20.0 / zoom;
            Float64 x = 0.0;
            Float64 y = 0.0;
            controller.GetView().GetViewport().ToScene( event.GetX(), event.GetY(), x, y );
            controller.SetPreviewRect( CSceneRect::Make( x - size * 0.5, y - size * 0.5, size, size ), true );
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_UP:
        {
            if ( 0 == m_connectorId )
                return false;
            const UInt64 connectorId = m_connectorId;
            m_connectorId = 0;
            controller.ClearPreview();
            const CSceneDocument& document = *controller.GetContext().GetDocument();
            const CSceneElement* dragged = document.FindElement( connectorId );
            CBoardConnector from;
            CBoardConnector to;
            if ( !controller.HitTest( event.GetX(), event.GetY(), place ) || BOARDPLACEKIND_ORDER_LABEL != place.GetKind() || place.GetElementId() == connectorId || GUCEF_NULL == dragged ||
                 !CBoardConnector::FromElement( *dragged, from ) || !CBoardConnector::FromElement( *document.FindElement( place.GetElementId() ), to ) )
                return true;
            if ( from.GetSource().GetElementId() != to.GetSource().GetElementId() || from.GetSource().GetPortId() != to.GetSource().GetPortId() )
            {
                controller.SetMessage( "The numbers belong to different outputs" );
                return true;
            }
            CSceneOperation batch = CSceneOperation::MakeBatch( "Change order" );
            CBoardChangeOutcome outcome;
            if ( CBoardConnectionOrder::MakeMoveTo( document, connectorId, controller.GetOrderNumber( place.GetElementId() ), batch ) )
                controller.Propose( batch, outcome );
            return true;
        }
        case BOARDINPUTEVENTTYPE_CANCEL:
        case BOARDINPUTEVENTTYPE_KEY_DOWN:
        {
            if ( 0 == m_connectorId || ( BOARDINPUTEVENTTYPE_KEY_DOWN == event.GetType() && event.GetKey() != "Escape" ) )
                return false;
            m_connectorId = 0;
            controller.ClearPreview();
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
