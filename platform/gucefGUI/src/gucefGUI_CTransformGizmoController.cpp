/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#include "gucefGUI_CTransformGizmoController.h"
#define GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#endif /* GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CTransformGizmoController::GizmoDragStartedEvent = "GUCEF::GUI::CTransformGizmoController::GizmoDragStartedEvent";
const CORE::CEvent CTransformGizmoController::GizmoDraggedEvent = "GUCEF::GUI::CTransformGizmoController::GizmoDraggedEvent";
const CORE::CEvent CTransformGizmoController::GizmoDragEndedEvent = "GUCEF::GUI::CTransformGizmoController::GizmoDragEndedEvent";
const CORE::CEvent CTransformGizmoController::GizmoDragCancelledEvent = "GUCEF::GUI::CTransformGizmoController::GizmoDragCancelledEvent";
const CORE::CEvent CTransformGizmoController::GizmoSettingsChangedEvent = "GUCEF::GUI::CTransformGizmoController::GizmoSettingsChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float32 DefaultTranslationStep = 0.01f;
const Float32 DefaultAngleStep = 0.26179938780f;    /* 15 degrees */
const UInt32 LeftButtonBit = 1u << (UInt32) MOUSEBUTTON_LEFT;

/** The modifier bit a key holds down while it is pressed, KEYMOD_NONE for another key */
UInt32
GetModifierOfKey( INPUT::KeyCode keyCode )
{
    switch ( keyCode )
    {
        case INPUT::KEYCODE_LCONTROL:
        case INPUT::KEYCODE_RCONTROL:   return (UInt32) INPUT::KEYMOD_CTRL;
        case INPUT::KEYCODE_LSHIFT:
        case INPUT::KEYCODE_RSHIFT:     return (UInt32) INPUT::KEYMOD_SHIFT;
        case INPUT::KEYCODE_LMENU:
        case INPUT::KEYCODE_RMENU:      return (UInt32) INPUT::KEYMOD_ALT;
        case INPUT::KEYCODE_LWIN:
        case INPUT::KEYCODE_RWIN:       return (UInt32) INPUT::KEYMOD_META;
        default:                        return (UInt32) INPUT::KEYMOD_NONE;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsSameDelta( const CTransformGizmoController::TGizmo::SDelta& a, const CTransformGizmoController::TGizmo::SDelta& b )
{
    return a.translation.x == b.translation.x && a.translation.y == b.translation.y && a.translation.z == b.translation.z && a.angle == b.angle;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTransformGizmoController::RegisterEvents( void )
{GUCEF_TRACE;

    GizmoDragStartedEvent.Initialize();
    GizmoDraggedEvent.Initialize();
    GizmoDragEndedEvent.Initialize();
    GizmoDragCancelledEvent.Initialize();
    GizmoSettingsChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::SGizmoDrag::SGizmoDrag( void )
    : handle( TGizmo::GIZMOHANDLE_NONE )
    , mode( TGizmo::GIZMOMODE_OFF )
    , space( TGizmo::GIZMOSPACE_WORLD )
    , delta()
    , pivot()
    , orientation()
    , snapped( false )
    , changed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::CTransformGizmoController( void )
    : CIViewportController()
    , CORE::CNotifier()
    , m_gizmo()
    , m_camera()
    , m_toldDelta()
    , m_translationStep( DefaultTranslationStep )
    , m_angleStep( DefaultAngleStep )
    , m_snapModifier( (UInt32) INPUT::KEYMOD_CTRL )
    , m_pointerX( 0 )
    , m_pointerY( 0 )
    , m_pointerKnown( false )
    , m_snapHeld( false )
    , m_swallowRelease( false )
    , m_enabled( true )
    , m_shortcutsEnabled( true )
    , m_changed( true )
{GUCEF_TRACE;

    RegisterEvents();
    m_gizmo.SetSnapSteps( m_translationStep, m_angleStep );
    m_gizmo.SetCamera( m_camera.GetEye(), m_camera.GetForward(), m_camera.GetVerticalFov() );
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::~CTransformGizmoController()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetCamera( const CViewportCamera& camera )
{GUCEF_TRACE;

    const UInt32 width = m_camera.GetSurfaceWidth();
    const UInt32 height = m_camera.GetSurfaceHeight();
    m_camera = camera;
    if ( 0 == m_camera.GetSurfaceWidth() || 0 == m_camera.GetSurfaceHeight() )
    {
        m_camera.SetSurfaceWidth( width );
        m_camera.SetSurfaceHeight( height );
    }
    m_gizmo.SetCamera( m_camera.GetEye(), m_camera.GetForward(), m_camera.GetVerticalFov() );
    m_changed = true;
}

/*-------------------------------------------------------------------------*/

const CViewportCamera&
CTransformGizmoController::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::SetTargetTransform( const MATH::CTPoint3D< Float32 >& pivot       ,
                                               const MATH::CTQuaternion< Float32 >& orientation )
{GUCEF_TRACE;

    if ( !m_gizmo.SetTransform( pivot, orientation ) )
        return false;
    m_changed = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetEnabled( bool enabled )
{GUCEF_TRACE;

    if ( enabled == m_enabled )
        return;
    m_enabled = enabled;
    m_changed = true;
    if ( !m_enabled )
    {
        SetHover( TGizmo::GIZMOHANDLE_NONE );
        CancelDrag();
    }
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::GetEnabled( void ) const
{GUCEF_TRACE;

    return m_enabled;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetMode( TGizmo::EMode mode )
{GUCEF_TRACE;

    if ( mode == m_gizmo.GetMode() )
        return;
    CancelDrag();
    m_gizmo.SetMode( mode );
    UpdateHover();
    m_changed = true;
    NotifyObservers( GizmoSettingsChangedEvent );
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::TGizmo::EMode
CTransformGizmoController::GetMode( void ) const
{GUCEF_TRACE;

    return m_gizmo.GetMode();
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::SetSpace( TGizmo::ESpace space )
{GUCEF_TRACE;

    if ( m_gizmo.IsDragging() )
        return false;
    if ( space == m_gizmo.GetSpace() )
        return true;
    m_gizmo.SetSpace( space );
    UpdateHover();
    m_changed = true;
    NotifyObservers( GizmoSettingsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::TGizmo::ESpace
CTransformGizmoController::GetSpace( void ) const
{GUCEF_TRACE;

    return m_gizmo.GetSpace();
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::ToggleSpace( void )
{GUCEF_TRACE;

    return SetSpace( TGizmo::GIZMOSPACE_WORLD == m_gizmo.GetSpace() ? TGizmo::GIZMOSPACE_LOCAL : TGizmo::GIZMOSPACE_WORLD );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetSnapSteps( Float32 translationStep, Float32 angleStep )
{GUCEF_TRACE;

    m_translationStep = translationStep;
    m_angleStep = angleStep;
    m_gizmo.SetSnapSteps( m_translationStep, m_angleStep );
}

/*-------------------------------------------------------------------------*/

Float32
CTransformGizmoController::GetTranslationSnapStep( void ) const
{GUCEF_TRACE;

    return m_translationStep;
}

/*-------------------------------------------------------------------------*/

Float32
CTransformGizmoController::GetAngleSnapStep( void ) const
{GUCEF_TRACE;

    return m_angleStep;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetSnapModifier( UInt32 modifiers )
{GUCEF_TRACE;

    m_snapModifier = modifiers;
}

/*-------------------------------------------------------------------------*/

UInt32
CTransformGizmoController::GetSnapModifier( void ) const
{GUCEF_TRACE;

    return m_snapModifier;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetKeyShortcutsEnabled( bool enabled )
{GUCEF_TRACE;

    m_shortcutsEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::GetKeyShortcutsEnabled( void ) const
{GUCEF_TRACE;

    return m_shortcutsEnabled;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetScreenFraction( Float32 fraction )
{GUCEF_TRACE;

    m_gizmo.SetScreenFraction( fraction );
    m_changed = true;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetColours( const TGizmo::SColours& colours )
{GUCEF_TRACE;

    m_gizmo.SetColours( colours );
    m_changed = true;
}

/*-------------------------------------------------------------------------*/

const CTransformGizmoController::TGizmo&
CTransformGizmoController::GetGizmo( void ) const
{GUCEF_TRACE;

    return m_gizmo;
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::IsDragging( void ) const
{GUCEF_TRACE;

    return m_gizmo.IsDragging();
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::TGizmo::EHandle
CTransformGizmoController::GetHoveredHandle( void ) const
{GUCEF_TRACE;

    return m_gizmo.GetHovered();
}

/*-------------------------------------------------------------------------*/

CTransformGizmoController::TGizmo::EHandle
CTransformGizmoController::GetActiveHandle( void ) const
{GUCEF_TRACE;

    return m_gizmo.GetActiveHandle();
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::CancelDrag( void )
{GUCEF_TRACE;

    if ( !m_gizmo.IsDragging() )
        return false;
    const TGizmo::EHandle handle = m_gizmo.GetActiveHandle();
    m_gizmo.CancelDrag();
    // the button may still be held: its release belongs to the drag that is gone
    m_swallowRelease = true;
    SetHover( TGizmo::GIZMOHANDLE_NONE );
    m_changed = true;
    m_toldDelta = m_gizmo.GetDelta();
    NotifyDrag( GizmoDragCancelledEvent, handle, m_gizmo.GetDelta() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::BuildDrawList( GEOMETRY::CDebugDrawList& list, UInt8 layer, UInt8 flags ) const
{GUCEF_TRACE;

    if ( m_enabled )
        m_gizmo.BuildDrawList( list, layer, flags );
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::ConsumeChanged( void )
{GUCEF_TRACE;

    const bool changed = m_changed;
    m_changed = false;
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CTransformGizmoController::GetPointerRay( GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    return m_camera.GetPickRay( (Float32) m_pointerX, (Float32) m_pointerY, ray );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetPointer( Int32 x, Int32 y, UInt32 modifiers )
{GUCEF_TRACE;

    m_pointerX = x;
    m_pointerY = y;
    m_pointerKnown = true;
    m_snapHeld = 0 != ( modifiers & m_snapModifier );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SetHover( TGizmo::EHandle handle )
{GUCEF_TRACE;

    if ( handle == m_gizmo.GetHovered() )
        return;
    m_gizmo.SetHovered( handle );
    m_changed = true;
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::UpdateHover( void )
{GUCEF_TRACE;

    if ( m_gizmo.IsDragging() )
        return;
    TGizmo::EHandle handle = TGizmo::GIZMOHANDLE_NONE;
    GEOMETRY::CTRay3D< Float32 > ray;
    if ( m_enabled && m_pointerKnown && GetPointerRay( ray ) )
        handle = m_gizmo.HitTest( ray, GUCEF_NULL );
    SetHover( handle );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::NotifyDrag( const CORE::CEvent& eventId     ,
                                       TGizmo::EHandle handle          ,
                                       const TGizmo::SDelta& delta     )
{GUCEF_TRACE;

    TGizmoDrag drag;
    drag.handle = handle;
    drag.mode = m_gizmo.GetMode();
    drag.space = m_gizmo.GetSpace();
    drag.delta = delta;
    drag.pivot = m_gizmo.GetPivot();
    drag.orientation = m_gizmo.GetOrientation();
    drag.snapped = m_gizmo.GetSnapping();
    drag.changed = !IsSameDelta( delta, TGizmo::SDelta() );
    TGizmoDragEventData eventData( drag );
    NotifyObservers( eventId, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::SolveDrag( void )
{GUCEF_TRACE;

    if ( !m_gizmo.IsDragging() )
        return;
    m_gizmo.SetSnapping( m_snapHeld );
    GEOMETRY::CTRay3D< Float32 > ray;
    if ( !GetPointerRay( ray ) || !m_gizmo.Drag( ray ) )
        return;
    if ( IsSameDelta( m_gizmo.GetDelta(), m_toldDelta ) )
        return;
    m_toldDelta = m_gizmo.GetDelta();
    m_changed = true;
    NotifyDrag( GizmoDraggedEvent, m_gizmo.GetActiveHandle(), m_toldDelta );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::CommitDrag( void )
{GUCEF_TRACE;

    // the release can be elsewhere than the last move: it counts. A handler of that event may cancel the drag
    SolveDrag();
    if ( !m_gizmo.IsDragging() )
    {
        m_swallowRelease = false;
        return;
    }
    const TGizmo::EHandle handle = m_gizmo.GetActiveHandle();
    const TGizmo::SDelta delta = m_gizmo.EndDrag();
    m_swallowRelease = false;
    UpdateHover();
    m_changed = true;
    NotifyDrag( GizmoDragEndedEvent, handle, delta );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers )
{GUCEF_TRACE;

    SetPointer( x, y, modifiers );
    const bool leftHeld = 0 != ( buttonStates & LeftButtonBit );
    if ( m_gizmo.IsDragging() )
    {
        if ( leftHeld )
        {
            ConsumeEvent();
            SolveDrag();
        }
        else
        {
            // the release never arrived
            CancelDrag();
            m_swallowRelease = false;
        }
        return;
    }
    if ( !leftHeld )
        m_swallowRelease = false;
    if ( m_swallowRelease )
    {
        ConsumeEvent();
        return;
    }
    if ( 0 != buttonStates )
    {
        // what another controller drags is not hovered over
        SetHover( TGizmo::GIZMOHANDLE_NONE );
        return;
    }
    UpdateHover();
    if ( TGizmo::GIZMOHANDLE_NONE != m_gizmo.GetHovered() )
        ConsumeEvent();
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnPointerButton( Int32 x, Int32 y, TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers )
{GUCEF_TRACE;

    SetPointer( x, y, modifiers );
    if ( m_gizmo.IsDragging() )
    {
        if ( MOUSEBUTTON_LEFT != button )
        {
            ConsumeEvent();
            return;
        }
        if ( !pressed )
        {
            ConsumeEvent();
            CommitDrag();
            return;
        }
        // a press without the release of the previous one: that drag is lost
        CancelDrag();
    }
    if ( MOUSEBUTTON_LEFT != button )
        return;
    if ( !pressed )
    {
        if ( m_swallowRelease )
        {
            m_swallowRelease = false;
            ConsumeEvent();
        }
        return;
    }

    m_swallowRelease = false;
    GEOMETRY::CTRay3D< Float32 > ray;
    if ( !m_enabled || !GetPointerRay( ray ) )
        return;
    const TGizmo::EHandle handle = m_gizmo.HitTest( ray, GUCEF_NULL );
    SetHover( handle );
    if ( TGizmo::GIZMOHANDLE_NONE == handle )
        return;
    // a press on a handle never reaches what is behind the gizmo, also when this ray cannot grab the handle
    ConsumeEvent();
    m_gizmo.SetSnapping( m_snapHeld );
    if ( !m_gizmo.BeginDrag( ray, handle ) )
    {
        m_swallowRelease = true;
        return;
    }
    m_toldDelta = m_gizmo.GetDelta();
    m_changed = true;
    NotifyDrag( GizmoDragStartedEvent, handle, m_toldDelta );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers )
{GUCEF_TRACE;

    if ( m_gizmo.IsDragging() )
        ConsumeEvent();
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers )
{GUCEF_TRACE;

    if ( !m_enabled )
        return;

    const bool shortcutKey = m_shortcutsEnabled &&
                             ( INPUT::KEYCODE_W == keyCode || INPUT::KEYCODE_E == keyCode || INPUT::KEYCODE_Q == keyCode || INPUT::KEYCODE_X == keyCode );

    if ( m_gizmo.IsDragging() )
    {
        if ( INPUT::KEYCODE_ESCAPE == keyCode )
        {
            if ( pressed )
            {
                ConsumeEvent();
                CancelDrag();
            }
            return;
        }
        // the snap modifier applies without a pointer move; whether the modifiers of its own key event include it differs per platform
        const UInt32 ownModifier = GetModifierOfKey( keyCode );
        UInt32 held = modifiers;
        if ( 0 != ownModifier )
            held = pressed ? ( modifiers | ownModifier ) : ( modifiers & ~ownModifier );
        const bool snap = 0 != ( held & m_snapModifier );
        if ( snap != m_snapHeld )
        {
            m_snapHeld = snap;
            SolveDrag();
        }
        // nothing behind the gizmo switches under a drag, with or without the snap modifier held
        if ( shortcutKey )
            ConsumeEvent();
        return;
    }

    if ( !shortcutKey || !pressed || 0 != ( modifiers & (UInt32) ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT | INPUT::KEYMOD_META ) ) )
        return;
    ConsumeEvent();
    switch ( keyCode )
    {
        case INPUT::KEYCODE_W:  { SetMode( TGizmo::GIZMOMODE_TRANSLATE ); break; }
        case INPUT::KEYCODE_E:  { SetMode( TGizmo::GIZMOMODE_ROTATE ); break; }
        case INPUT::KEYCODE_Q:  { SetMode( TGizmo::GIZMOMODE_OFF ); break; }
        case INPUT::KEYCODE_X:  { ToggleSpace(); break; }
        default:                { break; }
    }
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnPointerCaptureLost( void )
{GUCEF_TRACE;

    m_pointerKnown = false;
    CancelDrag();
    m_swallowRelease = false;
    SetHover( TGizmo::GIZMOHANDLE_NONE );
}

/*-------------------------------------------------------------------------*/

void
CTransformGizmoController::OnSurfaceResized( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_camera.SetSurfaceWidth( width );
    m_camera.SetSurfaceHeight( height );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTransformGizmoController::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::GUI::CTransformGizmoController";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
