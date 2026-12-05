/*
 *  AssetWorkbenchLib: tells a click on a viewport apart from a drag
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

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#include "AssetWorkbenchLib_CViewportClickTool.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CViewportClickTool::ClickedEvent = "GUCEF::ASSETWORKBENCH::CViewportClickTool::ClickedEvent";
const Int32 CViewportClickTool::ClickSlop;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CViewportClickTool::RegisterEvents( void )
{GUCEF_TRACE;

    ClickedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CViewportClickTool::CViewportClickTool( void )
    : CORE::CNotifier()
    , GUI::CIViewportController()
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_armed( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CViewportClickTool::~CViewportClickTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CViewportClickTool::IsNearPress( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    const Int32 dx = x - m_pressX;
    const Int32 dy = y - m_pressY;
    return dx >= -ClickSlop && dx <= ClickSlop && dy >= -ClickSlop && dy <= ClickSlop;
}

/*-------------------------------------------------------------------------*/

void
CViewportClickTool::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    // a drag that comes back to where it started is no click
    if ( m_armed && !IsNearPress( x, y ) )
        m_armed = false;
}

/*-------------------------------------------------------------------------*/

void
CViewportClickTool::OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    if ( GUI::MOUSEBUTTON_LEFT != button )
    {
        if ( pressed )
            m_armed = false;
        return;
    }
    if ( pressed )
    {
        m_armed = 0 == ( modifiers & ( INPUT::KEYMOD_SHIFT | INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT ) );
        m_pressX = x;
        m_pressY = y;
        return;
    }
    const bool clicked = m_armed && IsNearPress( x, y );
    m_armed = false;
    if ( clicked )
    {
        TClick click = { x, y };
        TClickedEventData data( click );
        NotifyObservers( ClickedEvent, &data );
    }
}

/*-------------------------------------------------------------------------*/

void
CViewportClickTool::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_armed = false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CViewportClickTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CViewportClickTool";
    return typeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
