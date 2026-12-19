/*
 *  AssetWorkbenchLib: picks the joints of a skeleton in a viewport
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

#include "AssetWorkbenchLib_CJointPickTool.h"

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

const CORE::CEvent CJointPickTool::ModeChangedEvent = "GUCEF::ASSETWORKBENCH::CJointPickTool::ModeChangedEvent";
const Int32 CJointPickTool::ClickSlop;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CJointPickTool::RegisterEvents( void )
{GUCEF_TRACE;

    ModeChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CJointPickTool::CJointPickTool( CIWorkbenchStage& stage, const COrbitController& controller, CSkeletonOverlay& overlay, CRigSelection& selection )
    : CORE::CNotifier()
    , GUI::CIViewportController()
    , m_stage( stage )
    , m_controller( controller )
    , m_overlay( overlay )
    , m_selection( selection )
    , m_surfaceWidth( 0 )
    , m_surfaceHeight( 0 )
    , m_pressX( 0 )
    , m_pressY( 0 )
    , m_pressModifiers( 0 )
    , m_armed( false )
    , m_active( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CJointPickTool::~CJointPickTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::SetActive( bool active )
{GUCEF_TRACE;

    m_active = active;
    m_armed = false;
    if ( !active )
        m_overlay.SetHoveredJoint( -1 );
}

/*-------------------------------------------------------------------------*/

bool
CJointPickTool::IsActive( void ) const
{GUCEF_TRACE;

    return m_active;
}

/*-------------------------------------------------------------------------*/

Int32
CJointPickTool::PickAt( Int32 surfaceX, Int32 surfaceY ) const
{GUCEF_TRACE;

    if ( !m_overlay.IsAttached() || !m_overlay.IsVisible() )
        return -1;
    GEOMETRY::CTRay3D< Float32 > ray;
    if ( !m_stage.GetPickRay( m_controller, surfaceX, surfaceY, m_surfaceWidth, m_surfaceHeight, ray ) )
        return -1;
    return m_overlay.PickJoint( ray );
}

/*-------------------------------------------------------------------------*/

bool
CJointPickTool::IsNearPress( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    const Int32 dx = x - m_pressX;
    const Int32 dy = y - m_pressY;
    return dx >= -ClickSlop && dx <= ClickSlop && dy >= -ClickSlop && dy <= ClickSlop;
}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    if ( m_armed && !IsNearPress( x, y ) )
        m_armed = false;
    // the joint under the pointer, while no button is held (a drag orbits)
    m_overlay.SetHoveredJoint( 0 == buttonStates ? PickAt( x, y ) : -1 );
}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_active )
        return;
    if ( GUI::MOUSEBUTTON_LEFT != button )
    {
        if ( pressed )
            m_armed = false;
        return;
    }
    if ( pressed )
    {
        m_armed = 0 == ( modifiers & INPUT::KEYMOD_ALT );
        m_pressX = x;
        m_pressY = y;
        m_pressModifiers = modifiers;
        return;
    }
    const bool clicked = m_armed && IsNearPress( x, y );
    m_armed = false;
    if ( !clicked )
        return;
    const Int32 joint = PickAt( x, y );
    const CORE::CString name = joint >= 0 ? m_overlay.GetJoint( (UInt32) joint ).name : CORE::CString::Empty;
    m_selection.Apply( name, CRigSelection::GetCombineForModifiers( m_pressModifiers | modifiers ) );
}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    // Tab switches the selection mode, also when the tool is not active (it is the Model mode then)
    if ( !pressed || INPUT::KEYCODE_TAB != keyCode || !m_overlay.IsAttached() )
        return;
    SetActive( !m_active );
    ConsumeEvent();
    NotifyObservers( ModeChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_armed = false;
}

/*-------------------------------------------------------------------------*/

void
CJointPickTool::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_surfaceWidth = width;
    m_surfaceHeight = height;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CJointPickTool::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString typeName = "GUCEF::ASSETWORKBENCH::CJointPickTool";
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
