/*
 *  gucefVECTORGFX: makes shapes, notes and frames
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

#ifndef GUCEF_VECTORGFX_CBOARDCONTEXT_H
#include "gucefVECTORGFX_CBoardContext.h"
#define GUCEF_VECTORGFX_CBOARDCONTEXT_H
#endif /* GUCEF_VECTORGFX_CBOARDCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDSELECTTOOL_H
#include "gucefVECTORGFX_CBoardSelectTool.h"
#define GUCEF_VECTORGFX_CBOARDSELECTTOOL_H
#endif /* GUCEF_VECTORGFX_CBOARDSELECTTOOL_H ? */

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

#include "gucefVECTORGFX_CBoardShapeTool.h"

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

const CORE::CString CBoardShapeTool::ToolId = "shape";

/*-------------------------------------------------------------------------*/

CBoardShapeTool::CBoardShapeTool( void )
    : CIBoardTool()
    , m_typeId( CBoardElementType::ShapeRectangle )
    , m_isDragging( false )
    , m_startX( 0.0 )
    , m_startY( 0.0 )
    , m_start()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardShapeTool::~CBoardShapeTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardShapeTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardShapeTool::IsBusy( void ) const
{GUCEF_TRACE;

    return m_isDragging;
}

/*-------------------------------------------------------------------------*/

void
CBoardShapeTool::SetTypeId( const CORE::CString& typeId )
{GUCEF_TRACE;

    m_typeId = typeId;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CBoardShapeTool::GetTypeId( void ) const
{GUCEF_TRACE;

    return m_typeId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardShapeTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    switch ( event.GetType() )
    {
        case BOARDINPUTEVENTTYPE_POINTER_DOWN:
        {
            if ( BOARDPOINTERBUTTON_LEFT != event.GetButton() )
                return false;
            controller.HitTestDrop( m_typeId, event.GetX(), event.GetY(), m_start );
            m_startX = event.GetX();
            m_startY = event.GetY();
            m_isDragging = true;
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_MOVE:
        {
            if ( !m_isDragging )
                return false;
            Float64 x = 0.0;
            Float64 y = 0.0;
            const Float64 zoom = controller.GetView().GetViewport().GetZoom();
            controller.GetView().GetViewport().ToScene( event.GetX() < m_startX ? event.GetX() : m_startX, event.GetY() < m_startY ? event.GetY() : m_startY, x, y );
            controller.SetPreviewRect( CSceneRect::Make( x, y, fabs( event.GetX() - m_startX ) / zoom, fabs( event.GetY() - m_startY ) / zoom ), true );
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_UP:
        {
            if ( !m_isDragging )
                return false;
            m_isDragging = false;
            const Float64 zoom = controller.GetView().GetViewport().GetZoom();
            const Float64 width = fabs( event.GetX() - m_startX ) / zoom;
            const Float64 height = fabs( event.GetY() - m_startY ) / zoom;
            const bool hasSize = width >= 8.0 && height >= 8.0;
            CBoardPlace place( m_start );
            if ( hasSize )
            {
                Float64 sceneX = 0.0;
                Float64 sceneY = 0.0;
                controller.GetView().GetViewport().ToScene( event.GetX() < m_startX ? event.GetX() : m_startX, event.GetY() < m_startY ? event.GetY() : m_startY, sceneX, sceneY );
                place.SetX( sceneX );
                place.SetY( sceneY );
            }
            controller.ClearPreview();
            CSceneOperation batch;
            UInt64 id = 0;
            if ( CBoardCommands::MakeCreate( controller, m_typeId, place, id, batch ) )
            {
                CSceneElement& element = batch.GetOperations().front().GetElements()[ 0 ];
                if ( hasSize && GUCEF_NULL != element.FindProperty( CSceneProperties::Size ) )
                    element.SetProperty( CSceneProperties::Size, CSceneValue::FromPair( width, height ) );
                CBoardChangeOutcome outcome;
                controller.ProposeAndSelect( batch, outcome );
            }
            else
            {
                controller.SetMessage( "This cannot be placed here" );
            }
            controller.SetActiveTool( CBoardSelectTool::ToolId );
            return true;
        }
        case BOARDINPUTEVENTTYPE_CANCEL:
        {
            const bool used = m_isDragging;
            m_isDragging = false;
            controller.ClearPreview();
            return used;
        }
        case BOARDINPUTEVENTTYPE_KEY_DOWN:
        {
            if ( event.GetKey() != "Enter" )
                return false;
            // by keyboard the element comes to the middle of the view
            CBoardPlace place;
            controller.HitTestDrop( m_typeId, controller.GetView().GetViewport().GetViewWidth() * 0.5, controller.GetView().GetViewport().GetViewHeight() * 0.5, place );
            CSceneOperation batch;
            UInt64 id = 0;
            CBoardChangeOutcome outcome;
            if ( CBoardCommands::MakeCreate( controller, m_typeId, place, id, batch ) )
                controller.ProposeAndSelect( batch, outcome );
            controller.SetActiveTool( CBoardSelectTool::ToolId );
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
