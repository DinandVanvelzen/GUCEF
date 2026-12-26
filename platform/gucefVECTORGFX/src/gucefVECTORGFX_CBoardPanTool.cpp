/*
 *  gucefVECTORGFX: moves the view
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

#include "gucefVECTORGFX_CBoardPanTool.h"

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

const CORE::CString CBoardPanTool::ToolId = "pan";

/*-------------------------------------------------------------------------*/

CBoardPanTool::CBoardPanTool( void )
    : CIBoardTool()
    , m_isDragging( false )
    , m_x( 0.0 )
    , m_y( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBoardPanTool::~CBoardPanTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBoardPanTool::GetId( void ) const
{GUCEF_TRACE;

    return ToolId;
}

/*-------------------------------------------------------------------------*/

bool
CBoardPanTool::IsBusy( void ) const
{GUCEF_TRACE;

    return m_isDragging;
}

/*-------------------------------------------------------------------------*/

bool
CBoardPanTool::OnEvent( CBoardController& controller, const CBoardInputEvent& event )
{GUCEF_TRACE;

    switch ( event.GetType() )
    {
        case BOARDINPUTEVENTTYPE_POINTER_DOWN:
        {
            m_isDragging = true;
            m_x = event.GetX();
            m_y = event.GetY();
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_MOVE:
        {
            if ( !m_isDragging )
                return false;
            controller.GetView().GetViewport().PanByPixels( event.GetX() - m_x, event.GetY() - m_y );
            m_x = event.GetX();
            m_y = event.GetY();
            return true;
        }
        case BOARDINPUTEVENTTYPE_POINTER_UP:
        case BOARDINPUTEVENTTYPE_CANCEL:
        {
            const bool used = m_isDragging;
            m_isDragging = false;
            return used;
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
