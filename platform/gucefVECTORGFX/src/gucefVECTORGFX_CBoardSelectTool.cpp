/*
 *  gucefVECTORGFX: selects and moves elements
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#include "gucefVECTORGFX_CBoardConnectionOrder.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H
#include "gucefVECTORGFX_CBoardConnectTool.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#include "gucefVECTORGFX_CBoardConnector.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#include "gucefVECTORGFX_CBoardGraphQuery.h"
#define GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H
#endif /* GUCEF_VECTORGFX_CBOARDGRAPHQUERY_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDORDERTOOL_H
#include "gucefVECTORGFX_CBoardOrderTool.h"
#define GUCEF_VECTORGFX_CBOARDORDERTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDORDERTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDTEXTTOOL_H
#include "gucefVECTORGFX_CBoardTextTool.h"
#define GUCEF_VECTORGFX_CBOARDTEXTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDTEXTTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#include "gucefVECTORGFX_CSceneDocument.h"
#define GUCEF_VECTORGFX_CSCENEDOCUMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEDOCUMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#include <math.h>

#include "gucefVECTORGFX_CBoardSelectTool.h"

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

const CORE::CString CBoardSelectTool::ToolId = "select";

/*-------------------------------------------------------------------------*/

namespace {

const Float64 DragDistance = 4.0;

/*-------------------------------------------------------------------------*/

Float64
Snap( Float64 value, Float64 grid )
{
    return grid > 0.0 ? floor( value / grid + 0.5 ) * grid : value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** What a click on the element selects: the outermost group that it is in, unless that one is selected already */
UInt64
GetClickedId( const CBoardController& controller, UInt64 elementId )
{
    const CSceneDocument& document = *controller.GetContext().GetDocument();
    const CSceneElement* element = document.FindElement( elementId );
    if ( GUCEF_NULL == element || controller.GetContext().IsAttachment( *element ) )
        return elementId;
    UInt64 result = elementId;
    for ( ; GUCEF_NULL != element; element = document.FindElement( element->GetParentId() ) )
        if ( element->GetTypeId() == CBoardElementType::Group )
            result = element->GetId();
    return result;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
Run( CBoardController& controller, const CSceneOperation& batch, bool isMade, bool selectMade )
{
    CBoardChangeOutcome outcome;
    if ( !isMade )
        return false;
    if ( selectMade )
        controller.ProposeAndSelect( batch, outcome );
    else
        controller.Propose( batch, outcome );
    return true;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBoardSelectTool::CBoardSelectTool( void )
    : CIBoardTool()
    , m_gesture( GESTURE_NONE )
    , m_place()
    , m_drop()
    , m_startX( 0.0 )
    , m_startY( 0.0 )
    , m_offsetX( 0.0 )
    , m_offsetY( 0.0 )
    , m_withBelow( false )
    , m_wasSelected( false )
    , m_modified( false )
    , m_rect()
    , m_before()
    , m_preview()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardSelectTool::~CBoardSelectTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardSelectTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::IsBusy( void ) const
{GUCEF_TRACE;

    return GESTURE_NONE != m_gesture;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::GetPreview( CSceneOperation& preview ) const
{GUCEF_TRACE;

    if ( GESTURE_MOVE != m_gesture && GESTURE_RESIZE != m_gesture )
        return false;
    preview = m_preview;
    return !m_preview.GetOperations().empty();
}

/*-------------------------------------------------------------------------*/

void
CBoardSelectTool::Reset( CBoardController& controller )
{GUCEF_TRACE;

    m_gesture = GESTURE_NONE;
    m_preview = CSceneOperation();
    controller.ClearPreview();
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    switch ( event.GetType() )
    {
        case BOARDINPUTEVENTTYPE_POINTER_DOWN:  return OnPointerDown( controller, event );
        case BOARDINPUTEVENTTYPE_POINTER_MOVE:  return OnPointerMove( controller, event );
        case BOARDINPUTEVENTTYPE_POINTER_UP:    return OnPointerUp( controller, event );
        case BOARDINPUTEVENTTYPE_DOUBLE_CLICK:  return OnDoubleClick( controller, event );
        case BOARDINPUTEVENTTYPE_KEY_DOWN:      return OnKey( controller, event );
        case BOARDINPUTEVENTTYPE_CANCEL:
        {
            if ( GESTURE_NONE == m_gesture )
                return false;
            if ( GESTURE_BOX == m_gesture )
            {
                controller.GetView().GetSelection().Clear();
                for ( GUCEF::set< UInt64 >::const_iterator i = m_before.begin(); i != m_before.end(); ++i )
                    controller.GetView().GetSelection().Add( *i );
            }
            Reset( controller );
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnPointerDown( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    if ( GESTURE_NONE != m_gesture )
        return true;
    if ( !controller.HitTest( event.GetX(), event.GetY(), m_place ) )
        return false;
    CBoardSelection& selection = controller.GetView().GetSelection();
    if ( BOARDPOINTERBUTTON_RIGHT == event.GetButton() )
    {
        // a menu is about what is under the pointer
        if ( 0 != m_place.GetElementId() && BOARDPLACEKIND_EMPTY != m_place.GetKind() )
        {
            const UInt64 id = GetClickedId( controller, m_place.GetElementId() );
            if ( !selection.Contains( id ) && !selection.Contains( m_place.GetElementId() ) )
                selection.Set( id );
        }
        else
        {
            selection.Clear();
        }
        return false;
    }
    if ( BOARDPOINTERBUTTON_LEFT != event.GetButton() )
        return false;

    m_startX = event.GetX();
    m_startY = event.GetY();
    m_offsetX = 0.0;
    m_offsetY = 0.0;
    m_modified = event.IsShiftDown() || event.IsControlDown();
    m_before = selection.GetIds();
    switch ( m_place.GetKind() )
    {
        case BOARDPLACEKIND_RESIZE_HANDLE:
        {
            m_gesture = GESTURE_RESIZE;
            controller.GetMeasure().GetBounds( controller.GetContext(), m_place.GetElementId(), m_rect );
            return true;
        }
        case BOARDPLACEKIND_PORT:
        case BOARDPLACEKIND_CONNECTOR_END:
        {
            if ( controller.GetContext().GetRights().CanConnect() && controller.StartGesture( CBoardConnectTool::ToolId, event ) )
                return true;
            break;
        }
        case BOARDPLACEKIND_ORDER_LABEL:
        {
            selection.Set( m_place.GetElementId() );
            controller.StartGesture( CBoardOrderTool::ToolId, event );
            return true;
        }
        case BOARDPLACEKIND_FOLD_MARK:
        {
            controller.SetFolded( m_place.GetElementId(), !controller.GetView().GetFolding().IsFolded( m_place.GetElementId() ) );
            return true;
        }
        case BOARDPLACEKIND_BADGE:
        case BOARDPLACEKIND_MARK:
        {
            selection.Set( m_place.GetElementId() );
            controller.RequestActivation( m_place );
            return true;
        }
        case BOARDPLACEKIND_EMPTY:
        {
            if ( !m_modified )
                selection.Clear();
            m_before = selection.GetIds();
            m_gesture = GESTURE_BOX;
            return true;
        }
        default:
            break;
    }

    UInt64 id = GetClickedId( controller, m_place.GetElementId() );
    if ( selection.Contains( m_place.GetElementId() ) )
        id = m_place.GetElementId();
    m_place.SetElementId( id );
    m_wasSelected = selection.Contains( id );
    if ( event.IsControlDown() )
        selection.Toggle( id );
    else
    if ( event.IsShiftDown() )
        selection.Add( id );
    else
    if ( !m_wasSelected )
        selection.Set( id );
    m_gesture = GESTURE_PRESSED;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnPointerMove( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    if ( GESTURE_NONE == m_gesture )
        return false;
    const CBoardContext& context = controller.GetContext();
    const Float64 zoom = controller.GetView().GetViewport().GetZoom();
    if ( GESTURE_PRESSED == m_gesture )
    {
        if ( fabs( event.GetX() - m_startX ) < DragDistance && fabs( event.GetY() - m_startY ) < DragDistance )
            return true;
        const CSceneElement* element = context.GetDocument()->FindElement( m_place.GetElementId() );
        if ( GUCEF_NULL == element || !controller.GetView().GetSelection().Contains( m_place.GetElementId() ) )
            return true;
        if ( context.IsAttachment( *element ) )
        {
            if ( !context.GetRights( *element ).CanEdit() )
                return true;
            m_gesture = GESTURE_ATTACHMENT;
        }
        else
        {
            m_withBelow = event.IsShiftDown() != context.MovesEverythingBelow();
            GUCEF::set< UInt64 > ids;
            CBoardCommands::GetMoveSet( controller, m_withBelow, ids );
            if ( ids.empty() )
                return true;
            m_gesture = GESTURE_MOVE;
        }
    }

    Float64 deltaX = ( event.GetX() - m_startX ) / zoom;
    Float64 deltaY = ( event.GetY() - m_startY ) / zoom;
    switch ( m_gesture )
    {
        case GESTURE_MOVE:
        {
            // the element under the pointer goes to the grid, and the others keep their distance to it
            Float64 x = 0.0;
            Float64 y = 0.0;
            context.GetDocument()->GetAbsolutePosition( m_place.GetElementId(), x, y );
            m_offsetX = Snap( x + deltaX, context.GetGridSize() ) - x;
            m_offsetY = Snap( y + deltaY, context.GetGridSize() ) - y;
            m_withBelow = event.IsShiftDown() != context.MovesEverythingBelow();
            if ( event.IsAltDown() )
            {
                // the copies are made at the end; until then a frame shows where
                CSceneRect bounds;
                controller.SetPreviewOffsets( TBoardOffsetMap() );
                if ( controller.GetContentBounds( true, bounds ) )
                {
                    bounds.SetX( bounds.GetX() + m_offsetX );
                    bounds.SetY( bounds.GetY() + m_offsetY );
                    controller.SetPreviewRect( bounds, true );
                }
                return true;
            }
            GUCEF::set< UInt64 > ids;
            CBoardCommands::GetMoveSet( controller, m_withBelow, ids );
            TBoardOffsetMap offsets;
            for ( GUCEF::set< UInt64 >::const_iterator i = ids.begin(); i != ids.end(); ++i )
                offsets[ *i ] = CVector2D( m_offsetX, m_offsetY );
            controller.SetPreviewRect( CSceneRect(), false );
            controller.SetPreviewOffsets( offsets );
            CBoardCommands::MakeMove( controller, m_offsetX, m_offsetY, m_withBelow, m_preview );
            return true;
        }
        case GESTURE_BOX:
        {
            Float64 x = 0.0;
            Float64 y = 0.0;
            controller.GetView().GetViewport().ToScene( event.GetX() < m_startX ? event.GetX() : m_startX, event.GetY() < m_startY ? event.GetY() : m_startY, x, y );
            m_rect = CSceneRect::Make( x, y, fabs( deltaX ), fabs( deltaY ) );
            controller.SetPreviewRect( m_rect, true );
            CBoardSelection& selection = controller.GetView().GetSelection();
            selection.Clear();
            for ( GUCEF::set< UInt64 >::const_iterator i = m_before.begin(); i != m_before.end(); ++i )
                selection.Add( *i );
            GUCEF::vector< UInt64 > ids;
            controller.GetElementsIn( m_rect, ids );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                CSceneRect bounds;
                const CBoardConnectorRoute* route = controller.GetRoutes().FindRoute( ids[ i ] );
                if ( GUCEF_NULL != route )
                    bounds = route->GetBounds();
                else
                    controller.GetMeasure().GetBounds( context, ids[ i ], bounds );
                if ( m_rect.Contains( bounds ) )
                    selection.Add( GetClickedId( controller, ids[ i ] ) );
            }
            return true;
        }
        case GESTURE_RESIZE:
        {
            CSceneRect bounds;
            if ( !controller.GetMeasure().GetBounds( context, m_place.GetElementId(), bounds ) )
                return true;
            const Float64 least = 8.0;
            Float64 left = bounds.GetX();
            Float64 top = bounds.GetY();
            Float64 right = bounds.GetX() + bounds.GetWidth();
            Float64 bottom = bounds.GetY() + bounds.GetHeight();
            const UInt32 handle = m_place.GetZoneIndex();
            if ( 0 == handle || 6 == handle || 7 == handle )
                left = Snap( left + deltaX, context.GetGridSize() );
            if ( handle >= 2 && handle <= 4 )
                right = Snap( right + deltaX, context.GetGridSize() );
            if ( handle <= 2 )
                top = Snap( top + deltaY, context.GetGridSize() );
            if ( handle >= 4 && handle <= 6 )
                bottom = Snap( bottom + deltaY, context.GetGridSize() );
            if ( right - left < least )
            {
                if ( left != bounds.GetX() )
                    left = right - least;
                else
                    right = left + least;
            }
            if ( bottom - top < least )
            {
                if ( top != bounds.GetY() )
                    top = bottom - least;
                else
                    bottom = top + least;
            }
            m_rect = CSceneRect::Make( left, top, right - left, bottom - top );
            controller.SetPreviewRect( m_rect, true );
            m_preview = CSceneOperation::MakeBatch( "Resize" );
            if ( m_rect.GetX() != bounds.GetX() || m_rect.GetY() != bounds.GetY() )
            {
                Float64 x = 0.0;
                Float64 y = 0.0;
                context.GetDocument()->FindElement( m_place.GetElementId() )->GetPosition( x, y );
                m_preview.GetOperations().push_back( CSceneOperation::MakeSet( m_place.GetElementId(), CSceneProperties::Position, CSceneValue::FromPair( x + m_rect.GetX() - bounds.GetX(), y + m_rect.GetY() - bounds.GetY() ) ) );
            }
            if ( m_rect.GetWidth() != bounds.GetWidth() || m_rect.GetHeight() != bounds.GetHeight() )
                m_preview.GetOperations().push_back( CSceneOperation::MakeSet( m_place.GetElementId(), CSceneProperties::Size, CSceneValue::FromPair( m_rect.GetWidth(), m_rect.GetHeight() ) ) );
            return true;
        }
        case GESTURE_ATTACHMENT:
        {
            const CSceneElement* element = context.GetDocument()->FindElement( m_place.GetElementId() );
            CBoardMeasuredElement measured;
            CSceneRect bounds;
            m_drop = CBoardPlace();
            if ( GUCEF_NULL != element && controller.HitTestDrop( element->GetTypeId(), event.GetX(), event.GetY(), m_drop ) && BOARDPLACEKIND_ZONE == m_drop.GetKind() &&
                 controller.GetMeasure().Measure( context, m_drop.GetElementId(), measured ) && controller.GetMeasure().GetBounds( context, m_drop.GetElementId(), bounds ) )
            {
                // a line where the row goes in
                Float64 y = context.FindType( *context.GetDocument()->FindElement( m_drop.GetElementId() ) )->FindZone( m_drop.GetZoneId() )->IsAboveTitle() ? 0.0 : measured.GetHeight();
                UInt32 index = 0;
                for ( size_t i=0; i<measured.GetAttachments().size(); ++i )
                {
                    if ( measured.GetAttachments()[ i ].GetZoneId() != m_drop.GetZoneId() || index > m_drop.GetZoneIndex() )
                        continue;
                    y = index == m_drop.GetZoneIndex() ? measured.GetAttachments()[ i ].GetRect().GetY() : measured.GetAttachments()[ i ].GetRect().GetY() + measured.GetAttachments()[ i ].GetRect().GetHeight();
                    ++index;
                }
                controller.SetPreviewRect( CSceneRect::Make( bounds.GetX(), bounds.GetY() + y - 1.0, bounds.GetWidth(), 2.0 ), true );
            }
            else
            {
                controller.SetPreviewRect( CSceneRect(), false );
            }
            return true;
        }
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnPointerUp( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    if ( GESTURE_NONE == m_gesture )
        return false;
    if ( BOARDPOINTERBUTTON_LEFT != event.GetButton() )
        return true;
    const EGesture gesture = m_gesture;
    const CSceneOperation preview = m_preview;
    CSceneOperation batch;
    if ( GESTURE_PRESSED != gesture && GESTURE_BOX != gesture )
        OnPointerMove( controller, event );
    const CSceneOperation last = m_preview;
    const CBoardContext& context = controller.GetContext();
    Reset( controller );
    switch ( gesture )
    {
        case GESTURE_PRESSED:
        {
            if ( m_wasSelected && !m_modified )
                controller.GetView().GetSelection().Set( m_place.GetElementId() );
            break;
        }
        case GESTURE_MOVE:
        {
            if ( event.IsAltDown() )
            {
                Run( controller, batch, CBoardCommands::MakeDuplicate( controller, m_offsetX, m_offsetY, batch ), true );
                break;
            }
            CBoardCommands::MakeMove( controller, m_offsetX, m_offsetY, m_withBelow, batch );
            // what is dropped into a frame, or out of one, changes its parent
            if ( !m_withBelow )
            {
                CBoardPlace place;
                GUCEF::vector< UInt64 > ids;
                CBoardCommands::GetTopSelection( controller, ids );
                const GUCEF::set< UInt64 > moved( ids.begin(), ids.end() );
                bool hasFrame = false;
                for ( size_t i=0; i<ids.size(); ++i )
                    hasFrame = hasFrame || context.GetDocument()->FindElement( ids[ i ] )->GetTypeId() == CBoardElementType::Frame;
                if ( !hasFrame )
                {
                    // the frame lies behind what is dropped
                    Float64 x = 0.0;
                    Float64 y = 0.0;
                    controller.GetView().GetViewport().ToScene( event.GetX(), event.GetY(), x, y );
                    GUCEF::vector< UInt64 > under;
                    controller.GetElementsIn( CSceneRect::Make( x, y, 0.0, 0.0 ), under );
                    UInt64 frameId = 0;
                    for ( size_t i=0; i<under.size(); ++i )
                        if ( context.GetDocument()->FindElement( under[ i ] )->GetTypeId() == CBoardElementType::Frame )
                            frameId = under[ i ];
                    CBoardCommands::MakeReparent( controller, moved, frameId, m_offsetX, m_offsetY, batch );
                }
            }
            Run( controller, batch, !batch.GetOperations().empty(), false );
            break;
        }
        case GESTURE_RESIZE:
        {
            Run( controller, last, !last.GetOperations().empty(), false );
            break;
        }
        case GESTURE_ATTACHMENT:
        {
            Run( controller, batch, CBoardCommands::MakeMoveAttachment( controller, m_place.GetElementId(), m_drop, batch ), false );
            break;
        }
        default:
            break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnDoubleClick( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    Reset( controller );
    CBoardPlace place;
    if ( BOARDPOINTERBUTTON_RIGHT == event.GetButton() || !controller.HitTest( event.GetX(), event.GetY(), place ) )
        return false;
    if ( BOARDPLACEKIND_EMPTY == place.GetKind() )
    {
        if ( controller.GetContext().GetRights().CanCreate() )
            controller.RequestSearch( place, CBoardConnectorEnd(), true );
        return true;
    }
    if ( BOARDPLACEKIND_ORDER_LABEL == place.GetKind() || BOARDPLACEKIND_ELEMENT == place.GetKind() || BOARDPLACEKIND_CONNECTOR == place.GetKind() )
    {
        CBoardTextTool* text = static_cast< CBoardTextTool* >( controller.FindTool( CBoardTextTool::ToolId ) );
        controller.GetView().GetSelection().Set( place.GetElementId() );
        if ( GUCEF_NULL != text && ( BOARDPLACEKIND_ORDER_LABEL == place.GetKind() ? text->Begin( controller, place.GetElementId(), CSceneProperties::ConnectionOrder ) : text->BeginDefault( controller, place.GetElementId() ) ) )
            return true;
        controller.RequestActivation( place );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::Walk( CBoardController& controller, EBoardSide direction )
{GUCEF_TRACE;

    CBoardSelection& selection = controller.GetView().GetSelection();
    const CBoardContext& context = controller.GetContext();
    const CSceneElement* element = context.GetDocument()->FindElement( selection.GetPrimary() );
    if ( GUCEF_NULL == element )
        return false;
    const CBoardGraphQuery graph( *context.GetDocument() );
    CBoardConnector connector;
    if ( CBoardConnector::FromElement( *element, connector ) )
    {
        const UInt64 id = graph.GetNodeId( BOARDSIDE_LEFT == direction ? connector.GetSource().GetElementId() : connector.GetTarget().GetElementId() );
        if ( 0 == id )
            return false;
        controller.GoTo( id );
        return true;
    }
    const UInt64 nodeId = context.GetNodeId( *context.GetDocument(), selection.GetPrimary() );
    TBoardConnectorVector connections;
    if ( BOARDSIDE_RIGHT == direction )
    {
        graph.GetConnections( nodeId, BOARDDIRECTION_OUTPUT, CORE::CString(), connections );
        for ( size_t i=0; i<connections.size(); ++i )
        {
            const UInt64 id = graph.GetNodeId( connections[ i ].GetTarget().GetElementId() );
            if ( 0 != id && controller.IsVisible( id ) )
                return controller.GoTo( id );
        }
        return false;
    }
    graph.GetConnections( nodeId, BOARDDIRECTION_INPUT, CORE::CString(), connections );
    if ( connections.empty() )
        return false;
    const UInt64 sourceId = graph.GetNodeId( connections[ 0 ].GetSource().GetElementId() );
    if ( 0 == sourceId )
        return false;
    if ( BOARDSIDE_LEFT == direction )
        return controller.GoTo( sourceId );
    GUCEF::vector< UInt64 > siblings;
    graph.GetTargets( sourceId, siblings );
    for ( size_t i=0; i<siblings.size(); ++i )
    {
        if ( siblings[ i ] != nodeId )
            continue;
        if ( BOARDSIDE_TOP == direction ? 0 == i : i + 1 == siblings.size() )
            return true;
        return controller.GoTo( siblings[ BOARDSIDE_TOP == direction ? i-1 : i+1 ] );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBoardSelectTool::OnKey( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    const CORE::CString& key = event.GetKey();
    CBoardContext& context = controller.GetContext();
    CBoardSelection& selection = controller.GetView().GetSelection();
    const UInt64 primaryId = selection.GetPrimary();
    CSceneOperation batch;
    if ( GESTURE_NONE != m_gesture )
    {
        if ( key != "Escape" )
            return false;
        CBoardInputEvent cancel;
        cancel.SetType( BOARDINPUTEVENTTYPE_CANCEL );
        return OnEvent( controller, cancel );
    }

    if ( event.IsControlDown() )
    {
        if ( key == "A" )
        {
            const GUCEF::vector< UInt64 >& order = context.GetDocument()->GetDrawingOrder();
            selection.Clear();
            for ( size_t i=0; i<order.size(); ++i )
            {
                const CSceneElement& element = *context.GetDocument()->FindElement( order[ i ] );
                if ( !CBoardContext::IsLayer( element ) && !context.IsAttachment( element ) && controller.IsVisible( order[ i ] ) )
                    selection.Add( GetClickedId( controller, order[ i ] ) );
            }
            return true;
        }
        if ( key == "D" )
            return Run( controller, batch, CBoardCommands::MakeDuplicate( controller, 2.0 * ( context.GetGridSize() > 0.0 ? context.GetGridSize() : 8.0 ), 2.0 * ( context.GetGridSize() > 0.0 ? context.GetGridSize() : 8.0 ), batch ), true );
        if ( key == "G" )
            return event.IsShiftDown() ? Run( controller, batch, CBoardCommands::MakeUngroup( controller, batch ), false ) : Run( controller, batch, CBoardCommands::MakeGroup( controller, batch ), true );
        if ( key == "PageUp" || key == "PageDown" )
            return Run( controller, batch, key == "PageUp" ? CBoardCommands::MakeToFront( controller, batch ) : CBoardCommands::MakeToBack( controller, batch ), false );
        // the size by the grid
        const Float64 grid = context.GetGridSize() > 0.0 ? context.GetGridSize() : 1.0;
        const Float64 wider = key == "Right" ? grid : ( key == "Left" ? -grid : 0.0 );
        const Float64 higher = key == "Down" ? grid : ( key == "Up" ? -grid : 0.0 );
        const CSceneElement* element = context.GetDocument()->FindElement( primaryId );
        Float64 width = 0.0;
        Float64 height = 0.0;
        if ( GUCEF_NULL == element || ( 0.0 == wider && 0.0 == higher ) || CBoardContext::IsConnector( *element ) || context.GetType( *element ).GetSizeRule().IsFromContent() )
            return false;
        CBoardMeasuredElement measured;
        controller.GetMeasure().Measure( context, primaryId, measured );
        width = measured.GetWidth() + wider;
        height = measured.GetHeight() + higher;
        if ( width < 8.0 || height < 8.0 )
            return true;
        return Run( controller, CSceneOperation::MakeSet( primaryId, CSceneProperties::Size, CSceneValue::FromPair( width, height ) ), true, false );
    }

    if ( key == "Delete" )
        return Run( controller, batch, CBoardCommands::MakeDelete( controller, batch ), false );
    if ( key == "Left" || key == "Right" || key == "Up" || key == "Down" )
    {
        const EBoardSide side = key == "Left" ? BOARDSIDE_LEFT : ( key == "Right" ? BOARDSIDE_RIGHT : ( key == "Up" ? BOARDSIDE_TOP : BOARDSIDE_BOTTOM ) );
        const Float64 x = BOARDSIDE_LEFT == side ? -1.0 : ( BOARDSIDE_RIGHT == side ? 1.0 : 0.0 );
        const Float64 y = BOARDSIDE_TOP == side ? -1.0 : ( BOARDSIDE_BOTTOM == side ? 1.0 : 0.0 );
        if ( selection.GetIds().empty() )
        {
            controller.GetView().GetViewport().PanByPixels( -48.0 * x, -48.0 * y );
            return true;
        }
        GUCEF::set< UInt64 > ids;
        CBoardCommands::GetMoveSet( controller, event.IsShiftDown() != context.MovesEverythingBelow(), ids );
        const CSceneElement* element = context.GetDocument()->FindElement( primaryId );
        if ( !event.IsAltDown() && GUCEF_NULL != element && context.IsAttachment( *element ) )
        {
            // rows are walked up and down, and moved with Shift
            CBoardMeasuredElement measured;
            controller.GetMeasure().Measure( context, element->GetParentId(), measured );
            for ( size_t i=0; i<measured.GetAttachments().size(); ++i )
            {
                if ( measured.GetAttachments()[ i ].GetElementId() != primaryId || 0.0 == y )
                    continue;
                const bool isLast = y < 0.0 ? 0 == i : i + 1 == measured.GetAttachments().size();
                if ( isLast )
                    return true;
                const CBoardMeasuredPart& other = measured.GetAttachments()[ y < 0.0 ? i-1 : i+1 ];
                if ( !event.IsShiftDown() )
                {
                    selection.Set( other.GetElementId() );
                    return true;
                }
                CBoardPlace place;
                place.SetKind( BOARDPLACEKIND_ZONE );
                place.SetElementId( element->GetParentId() );
                place.SetZoneId( other.GetZoneId() );
                for ( size_t n=0; n<measured.GetAttachments().size() && measured.GetAttachments()[ n ].GetElementId() != other.GetElementId(); ++n )
                    if ( measured.GetAttachments()[ n ].GetZoneId() == other.GetZoneId() )
                        place.SetZoneIndex( place.GetZoneIndex() + 1 );
                const bool sameZone = measured.GetAttachments()[ i ].GetZoneId() == other.GetZoneId();
                if ( ( sameZone && y > 0.0 ) || ( !sameZone && y < 0.0 ) )
                    place.SetZoneIndex( place.GetZoneIndex() + 1 );
                return Run( controller, batch, CBoardCommands::MakeMoveAttachment( controller, primaryId, place, batch ), false );
            }
            return true;
        }
        if ( event.IsAltDown() || ids.empty() )
            return Walk( controller, side );
        const Float64 grid = context.GetGridSize() > 0.0 ? context.GetGridSize() : 1.0;
        return Run( controller, batch, CBoardCommands::MakeMove( controller, x * grid, y * grid, event.IsShiftDown() != context.MovesEverythingBelow(), batch ), false );
    }
    if ( key == "Tab" )
    {
        const GUCEF::vector< UInt64 >& order = context.GetDocument()->GetDrawingOrder();
        GUCEF::vector< UInt64 > ids;
        size_t current = ~(size_t) 0;
        const UInt64 from = context.GetNodeId( *context.GetDocument(), primaryId );
        for ( size_t i=0; i<order.size(); ++i )
        {
            const CSceneElement& element = *context.GetDocument()->FindElement( order[ i ] );
            if ( CBoardContext::IsLayer( element ) || context.IsAttachment( element ) || element.GetTypeId() == CBoardElementType::Group || !controller.IsVisible( order[ i ] ) )
                continue;
            if ( order[ i ] == from )
                current = ids.size();
            ids.push_back( order[ i ] );
        }
        if ( ids.empty() )
            return false;
        if ( ~(size_t) 0 == current )
            current = event.IsShiftDown() ? 0 : ids.size() - 1;
        controller.GoTo( ids[ ( current + ( event.IsShiftDown() ? ids.size() - 1 : 1 ) ) % ids.size() ] );
        return true;
    }
    if ( 0 == primaryId )
    {
        if ( key == "Space" || key == "Escape" )
            return false;
        if ( key == "Insert" && context.GetRights().CanCreate() )
        {
            CBoardPlace place;
            Float64 x = 0.0;
            Float64 y = 0.0;
            controller.GetPointer( x, y );
            controller.HitTest( x, y, place );
            controller.RequestSearch( place, CBoardConnectorEnd(), true );
            return true;
        }
        return false;
    }

    const CSceneElement* element = context.GetDocument()->FindElement( primaryId );
    if ( GUCEF_NULL == element )
        return false;
    if ( key == "Escape" )
    {
        if ( context.IsAttachment( *element ) )
            selection.Set( element->GetParentId() );
        else
            selection.Clear();
        return true;
    }
    if ( key == "Plus" || key == "Minus" )
    {
        const bool fold = key == "Minus";
        if ( fold && !controller.CanFold( primaryId ) )
            return false;
        controller.SetFolded( primaryId, fold );
        return true;
    }
    if ( key == "Enter" )
    {
        CBoardMeasuredElement measured;
        if ( !context.IsAttachment( *element ) && controller.GetMeasure().Measure( context, primaryId, measured ) && !measured.GetAttachments().empty() )
        {
            selection.Set( measured.GetAttachments()[ 0 ].GetElementId() );
            return true;
        }
    }
    CBoardTextTool* text = static_cast< CBoardTextTool* >( controller.FindTool( CBoardTextTool::ToolId ) );
    if ( key == "Enter" || key == "F2" )
    {
        if ( GUCEF_NULL != text && text->BeginDefault( controller, primaryId ) )
            return true;
        CBoardPlace place;
        place.SetKind( CBoardContext::IsConnector( *element ) ? BOARDPLACEKIND_CONNECTOR : BOARDPLACEKIND_ELEMENT );
        place.SetElementId( primaryId );
        controller.RequestActivation( place );
        return true;
    }
    if ( key == "Insert" && context.GetRights().CanCreate() )
    {
        // a new node behind this one, at its first output
        CBoardPlace place;
        CSceneRect bounds;
        CBoardConnectorEnd end;
        controller.GetContentBounds( true, bounds );
        place.SetKind( BOARDPLACEKIND_EMPTY );
        place.SetX( bounds.GetX() + bounds.GetWidth() + 60.0 );
        place.SetY( bounds.GetY() );
        const CBoardElementType type = context.GetType( *element );
        TBoardPortVector ports;
        type.GetPorts( *element, ports );
        for ( size_t i=0; i<ports.size() && 0 == end.GetElementId(); ++i )
            if ( BOARDDIRECTION_OUTPUT == ports[ i ].GetDirection() )
                end = CBoardConnectorEnd::AtPort( primaryId, ports[ i ].GetId() );
        controller.RequestSearch( place, end, true );
        return true;
    }
    if ( key == "L" || key == "T" )
        return context.GetRights().CanConnect() && controller.StartGesture( CBoardConnectTool::ToolId, event );

    const UInt64 numberedId = CBoardCommands::FindNumberedConnection( controller, primaryId );
    if ( 0 == numberedId )
        return false;
    if ( key == "PageUp" || key == "PageDown" )
        return Run( controller, batch, CBoardCommands::MakeReorder( controller, numberedId, key == "PageUp" ? -1 : 1, batch ), false ) || 0 != numberedId;
    if ( 1 == key.Length() && key[ 0 ] >= '1' && key[ 0 ] <= '9' )
    {
        if ( GUCEF_NULL == text || !text->Begin( controller, numberedId, CSceneProperties::ConnectionOrder ) )
            return false;
        text->SetText( key );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
