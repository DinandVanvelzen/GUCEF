/*
 *  gucefGUI_TestApp: Test application for the gucefGUI module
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

#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

typedef GUI::CTransformGizmoController          TController;
typedef GUI::CTransformGizmoController::TGizmo  TGizmo;
typedef MATH::CTPoint3D< Float32 >              TPoint;
typedef MATH::CTVector3D< Float32 >             TVector;
typedef MATH::CTQuaternion< Float32 >           TQuaternion;

const Float32 HalfPi = 1.57079632679f;
const UInt32 Width = 640;
const UInt32 Height = 480;
const UInt32 LeftHeld = 1u << (UInt32) GUI::MOUSEBUTTON_LEFT;
const UInt32 RightHeld = 1u << (UInt32) GUI::MOUSEBUTTON_RIGHT;
const UInt32 Ctrl = (UInt32) INPUT::KEYMOD_CTRL;

/** What a pixel is at the depth of the pivot of the default camera: 2 * 10 * tan( 22.5 degrees ) / 480 */
const Float32 PixelSize = 0.01726f;

struct SPixel
{
    Int32 x;
    Int32 y;
};

/** The pixel at which the camera sees a point: the way back of CViewportCamera::GetPickRay() */
SPixel
Project( const GUI::CViewportCamera& camera, Float32 x, Float32 y, Float32 z = 0.0f )
{
    const Float32 rx = x - camera.GetEye().x, ry = y - camera.GetEye().y, rz = z - camera.GetEye().z;
    const Float32 depth = rx * camera.GetForward().x + ry * camera.GetForward().y + rz * camera.GetForward().z;
    const Float32 across = ( rx * camera.GetRight().x + ry * camera.GetRight().y + rz * camera.GetRight().z ) / depth;
    const Float32 above = ( rx * camera.GetUp().x + ry * camera.GetUp().y + rz * camera.GetUp().z ) / depth;
    const Float32 tanHalf = tanf( 0.5f * camera.GetVerticalFov() );
    SPixel pixel;
    pixel.x = (Int32) floorf( ( across / ( tanHalf * camera.GetAspect() ) + 1.0f ) * 0.5f * (Float32) camera.GetSurfaceWidth() + 0.5f );
    pixel.y = (Int32) floorf( ( 1.0f - above / tanHalf ) * 0.5f * (Float32) camera.GetSurfaceHeight() + 0.5f );
    return pixel;
}

bool
Near( Float32 a, Float32 b, Float32 tolerance = 2.0f * PixelSize )
{
    return fabsf( a - b ) <= tolerance;
}

/** The recorders of the events of a controller */
class CGizmoEvents
{
    public:

    CEventRecorder started;
    CEventRecorder dragged;
    CEventRecorder ended;
    CEventRecorder cancelled;
    CEventRecorder settings;

    explicit CGizmoEvents( TController& controller )
        : started( &controller, TController::GizmoDragStartedEvent )
        , dragged( &controller, TController::GizmoDraggedEvent )
        , ended( &controller, TController::GizmoDragEndedEvent )
        , cancelled( &controller, TController::GizmoDragCancelledEvent )
        , settings( &controller, TController::GizmoSettingsChangedEvent )
    {
    }

    static const TController::TGizmoDrag* Data( const CEventRecorder& recorder )
    {
        TController::TGizmoDragEventData* data = recorder.Last< TController::TGizmoDragEventData >();
        return GUCEF_NULL == data ? GUCEF_NULL : &data->GetData();
    }
};

/** Cancels the drag of a controller from the handler of one of its events */
class CCancellingObserver : public CORE::CObserver
{
    public:

    TController* controller;
    CORE::CEvent eventId;

    CCancellingObserver( TController& target, const CORE::CEvent& id ) : CORE::CObserver(), controller( &target ), eventId( id )
    {
        SubscribeTo( controller, id );
    }

    virtual ~CCancellingObserver() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id == eventId )
            controller->CancelDrag();
    }
};

/** The tool or camera behind the gizmo in a chain: counts what reaches it */
class CBehindController : public GUI::CIViewportController
{
    public:

    UInt32 moves;
    UInt32 downs;
    UInt32 ups;
    UInt32 keys;
    UInt32 wheels;

    CBehindController( void ) : GUI::CIViewportController(), moves( 0 ), downs( 0 ), ups( 0 ), keys( 0 ), wheels( 0 ) {}

    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE { ++moves; }
    virtual void OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE { if ( pressed ) ++downs; else ++ups; }
    virtual void OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE { ++wheels; }
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE { ++keys; }
};

/** Passes input into a controller as a surface does, and says whether it was taken */
bool
Move( GUI::CIViewportController& controller, const SPixel& at, UInt32 buttons = 0, UInt32 modifiers = 0 )
{
    controller.ClearEventConsumed();
    controller.OnPointerMove( at.x, at.y, buttons, modifiers );
    return controller.IsEventConsumed();
}

bool
Button( GUI::CIViewportController& controller, const SPixel& at, bool pressed, UInt32 modifiers = 0, GUI::TMouseButton button = GUI::MOUSEBUTTON_LEFT )
{
    controller.ClearEventConsumed();
    controller.OnPointerButton( at.x, at.y, button, pressed, 1, modifiers );
    return controller.IsEventConsumed();
}

bool
Key( GUI::CIViewportController& controller, INPUT::KeyCode key, bool pressed, UInt32 modifiers = 0 )
{
    controller.ClearEventConsumed();
    controller.OnKey( key, pressed, modifiers );
    return controller.IsEventConsumed();
}

bool
Wheel( GUI::CIViewportController& controller )
{
    controller.ClearEventConsumed();
    controller.OnWheel( 0, 0, 1, 0 );
    return controller.IsEventConsumed();
}

/** A controller with the default camera on a surface of 640 x 480 and the gizmo at the origin */
void
Prepare( TController& controller )
{
    controller.OnSurfaceResized( Width, Height );
    controller.SetTargetTransform( TPoint( 0.0f, 0.0f, 0.0f ), TQuaternion() );
}

/** A point on the translate arrow of the world X axis */
SPixel
OnArrowX( const TController& controller, Float32 along = 0.75f )
{
    return Project( controller.GetCamera(), along * controller.GetGizmo().GetScale(), 0.0f );
}

/** A pixel with nothing of the gizmo under it */
SPixel
Beside( void )
{
    SPixel pixel = { 40, 430 };
    return pixel;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestCameraAndHover( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: The camera makes pick rays through the pixels of its surface" )
    try
    {
        GUI::CViewportCamera camera;
        GEOMETRY::CTRay3D< Float32 > ray;
        ASSERT_FALSE( camera.GetPickRay( 10.0f, 10.0f, ray ) );
        camera.SetSurfaceWidth( Width );
        camera.SetSurfaceHeight( Height );
        ASSERT_TRUE( Near( camera.GetAspect(), 4.0f / 3.0f, 1e-5f ) );
        ASSERT_TRUE( camera.GetPickRay( 320.0f, 240.0f, ray ) );
        ASSERT_TRUE( Near( ray.origin.z, 10.0f, 1e-5f ) && Near( ray.direction.AsVector().x, 0.0f, 1e-5f ) && Near( ray.direction.AsVector().z, -1.0f, 1e-5f ) );
        // the top right corner: up by tan( fov / 2 ) and right by that times the aspect, at distance 1
        ASSERT_TRUE( camera.GetPickRay( 640.0f, 0.0f, ray ) );
        const TVector d = ray.direction.AsVector();
        const Float32 tanHalf = tanf( 0.5f * camera.GetVerticalFov() );
        ASSERT_TRUE( Near( d.x / -d.z, tanHalf * 4.0f / 3.0f, 1e-5f ) && Near( d.y / -d.z, tanHalf, 1e-5f ) );
        camera.SetAspectOverride( 2.0f );
        ASSERT_TRUE( camera.GetPickRay( 640.0f, 0.0f, ray ) );
        ASSERT_TRUE( Near( ray.direction.AsVector().x / -ray.direction.AsVector().z, tanHalf * 2.0f, 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: The handle under the pointer is highlighted, and only then is the move taken" )
    try
    {
        TController controller;
        ASSERT_TRUE( 0 == controller.GetCamera().GetSurfaceWidth() );
        const SPixel centre = { 320, 240 };
        ASSERT_FALSE( Move( controller, centre ) );     // no surface size: nothing is hit
        Prepare( controller );
        ASSERT_TRUE( Near( controller.GetGizmo().GetScale(), 2.0f * 10.0f * tanf( 0.5f * controller.GetCamera().GetVerticalFov() ) * 0.15f, 1e-4f ) );
        controller.ConsumeChanged();
        ASSERT_TRUE( Move( controller, OnArrowX( controller ) ) );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_TRANSLATE_X == controller.GetHoveredHandle() );
        ASSERT_TRUE( controller.ConsumeChanged() );
        ASSERT_TRUE( Move( controller, OnArrowX( controller, 0.8f ) ) );
        ASSERT_FALSE( controller.ConsumeChanged() );

        // the lit handle is drawn in the highlight colour
        GEOMETRY::CDebugDrawList list;
        controller.BuildDrawList( list, 3, GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY );
        ASSERT_TRUE( list.GetSegmentCount() > 0 && controller.GetGizmo().GetColours().highlight == list.GetSegment( 0 ).colour );
        ASSERT_TRUE( 3 == list.GetSegment( 0 ).layer && GEOMETRY::CDebugDrawList::DRAWFLAG_XRAY == list.GetSegment( 0 ).flags );

        ASSERT_FALSE( Move( controller, Beside() ) );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_NONE == controller.GetHoveredHandle() && controller.ConsumeChanged() );

        // while another button is held nothing is hovered or taken
        ASSERT_FALSE( Move( controller, OnArrowX( controller ), RightHeld ) );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_NONE == controller.GetHoveredHandle() );

        // disabled: nothing to see and nothing taken
        ASSERT_TRUE( Move( controller, OnArrowX( controller ) ) );
        controller.SetEnabled( false );
        list.Clear();
        controller.BuildDrawList( list, 0, 0 );
        ASSERT_TRUE( list.IsEmpty() && TGizmo::GIZMOHANDLE_NONE == controller.GetHoveredHandle() );
        ASSERT_FALSE( Move( controller, OnArrowX( controller ) ) );
        ASSERT_FALSE( Button( controller, OnArrowX( controller ), true ) );
        ASSERT_FALSE( controller.IsDragging() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDragging( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: A drag of an axis moves along it and is told as started, dragged and ended, with the delta from its start" )
    try
    {
        TController controller;
        Prepare( controller );
        CGizmoEvents events( controller );
        const SPixel grab = OnArrowX( controller );
        const Float32 grabbed = 0.75f * controller.GetGizmo().GetScale();

        // beside the handles and with other buttons nothing starts
        ASSERT_FALSE( Button( controller, Beside(), true ) );
        ASSERT_FALSE( Button( controller, Beside(), false ) );
        ASSERT_FALSE( Button( controller, grab, true, 0, GUI::MOUSEBUTTON_RIGHT ) );
        ASSERT_TRUE( 0 == events.started.count );

        ASSERT_TRUE( Button( controller, grab, true ) );
        ASSERT_TRUE( controller.IsDragging() && TGizmo::GIZMOHANDLE_TRANSLATE_X == controller.GetActiveHandle() );
        ASSERT_TRUE( 1 == events.started.count && !CGizmoEvents::Data( events.started )->changed );
        ASSERT_FALSE( controller.SetTargetTransform( TPoint( 5.0f, 0.0f, 0.0f ), TQuaternion() ) );
        ASSERT_FALSE( controller.SetSpace( TGizmo::GIZMOSPACE_LOCAL ) );
        ASSERT_TRUE( Wheel( controller ) );

        ASSERT_TRUE( Move( controller, Project( controller.GetCamera(), grabbed + 1.0f, 0.5f ), LeftHeld ) );
        ASSERT_TRUE( 1 == events.dragged.count );
        const TController::TGizmoDrag* drag = CGizmoEvents::Data( events.dragged );
        ASSERT_TRUE( drag->changed && !drag->snapped && TGizmo::GIZMOHANDLE_TRANSLATE_X == drag->handle && TGizmo::GIZMOMODE_TRANSLATE == drag->mode );
        ASSERT_TRUE( Near( drag->delta.translation.x, 1.0f ) && Near( drag->delta.translation.y, 0.0f, 1e-5f ) && Near( drag->delta.translation.z, 0.0f, 1e-5f ) );
        ASSERT_TRUE( Near( drag->pivot.x, 1.0f ) );

        // a move that changes nothing is not told again
        ASSERT_TRUE( Move( controller, Project( controller.GetCamera(), grabbed + 1.0f, 0.5f ), LeftHeld ) );
        ASSERT_TRUE( 1 == events.dragged.count );

        // the release is elsewhere than the last move: it counts
        ASSERT_TRUE( Button( controller, Project( controller.GetCamera(), grabbed + 2.0f, 0.0f ), false ) );
        ASSERT_FALSE( controller.IsDragging() );
        ASSERT_TRUE( 2 == events.dragged.count && 1 == events.ended.count && 0 == events.cancelled.count );
        drag = CGizmoEvents::Data( events.ended );
        ASSERT_TRUE( drag->changed && Near( drag->delta.translation.x, 2.0f ) && Near( controller.GetGizmo().GetPivot().x, 2.0f ) );
        ASSERT_TRUE( controller.SetTargetTransform( TPoint( 0.0f, 0.0f, 0.0f ), TQuaternion() ) );

        // a click on a handle without a move starts and ends, without a change
        ASSERT_TRUE( Button( controller, grab, true ) );
        ASSERT_TRUE( Button( controller, grab, false ) );
        ASSERT_TRUE( 2 == events.ended.count && !CGizmoEvents::Data( events.ended )->changed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: A ring rotates about its axis" )
    try
    {
        TController controller;
        Prepare( controller );
        controller.SetMode( TGizmo::GIZMOMODE_ROTATE );
        CGizmoEvents events( controller );
        const Float32 s = controller.GetGizmo().GetScale();
        const Float32 c = 0.70710678f;
        ASSERT_TRUE( Button( controller, Project( controller.GetCamera(), c * s, c * s ), true ) );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_ROTATE_Z == controller.GetActiveHandle() );
        ASSERT_TRUE( Move( controller, Project( controller.GetCamera(), -c * s, c * s ), LeftHeld ) );
        ASSERT_TRUE( Button( controller, Project( controller.GetCamera(), -c * s, c * s ), false ) );
        const TController::TGizmoDrag* drag = CGizmoEvents::Data( events.ended );
        ASSERT_TRUE( GUCEF_NULL != drag && drag->changed && Near( drag->delta.angle, HalfPi, 0.03f ) );
        const TPoint moved = drag->delta.Apply( TPoint( 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( Near( moved.x, 0.0f, 0.03f ) && Near( moved.y, 1.0f, 0.03f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: In local space the handles follow the orientation of what is edited, and X toggles between local and world" )
    try
    {
        TController controller;
        Prepare( controller );
        const TQuaternion turned = TQuaternion::FromAxisAngle( MATH::CTDirectionVector3D< Float32 >::FromNormalized( TVector::UnitZ() ), MATH::CTRadian< Float32 >( HalfPi ) );
        ASSERT_TRUE( controller.SetTargetTransform( TPoint( 0.0f, 0.0f, 0.0f ), turned ) );
        CGizmoEvents events( controller );
        const SPixel above = Project( controller.GetCamera(), 0.0f, 0.75f * controller.GetGizmo().GetScale() );

        ASSERT_TRUE( Move( controller, above ) );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_TRANSLATE_Y == controller.GetHoveredHandle() );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_X, true ) );
        ASSERT_TRUE( TGizmo::GIZMOSPACE_LOCAL == controller.GetSpace() && 1 == events.settings.count );
        // the highlight follows without a move: the local X axis points up now
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_TRANSLATE_X == controller.GetHoveredHandle() );
        ASSERT_TRUE( Button( controller, above, true ) );
        ASSERT_TRUE( Button( controller, Project( controller.GetCamera(), 0.4f, 0.75f * controller.GetGizmo().GetScale() + 1.0f ), false ) );
        const TController::TGizmoDrag* drag = CGizmoEvents::Data( events.ended );
        ASSERT_TRUE( GUCEF_NULL != drag && TGizmo::GIZMOSPACE_LOCAL == drag->space );
        ASSERT_TRUE( Near( drag->delta.translation.x, 0.0f, 1e-4f ) && Near( drag->delta.translation.y, 1.0f ) );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_X, true ) );
        ASSERT_TRUE( TGizmo::GIZMOSPACE_WORLD == controller.GetSpace() && 2 == events.settings.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: The snap modifier snaps the drag to the steps, also when it is pressed or let go without a move" )
    try
    {
        TController controller;
        Prepare( controller );
        ASSERT_TRUE( Ctrl == controller.GetSnapModifier() );
        controller.SetSnapSteps( 0.5f, HalfPi / 6.0f );
        CGizmoEvents events( controller );
        const Float32 grabbed = 0.75f * controller.GetGizmo().GetScale();
        const SPixel target = Project( controller.GetCamera(), grabbed + 0.7f, 0.0f );

        ASSERT_TRUE( Button( controller, OnArrowX( controller ), true ) );
        ASSERT_TRUE( Move( controller, target, LeftHeld, Ctrl ) );
        ASSERT_TRUE( CGizmoEvents::Data( events.dragged )->snapped && Near( CGizmoEvents::Data( events.dragged )->delta.translation.x, 0.5f, 1e-5f ) );
        // let go of Ctrl: whether the modifiers of the key event still hold it differs per platform
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_LCONTROL, false, Ctrl ) );
        ASSERT_TRUE( !CGizmoEvents::Data( events.dragged )->snapped && Near( CGizmoEvents::Data( events.dragged )->delta.translation.x, 0.7f ) );
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_RCONTROL, true, 0 ) );
        ASSERT_TRUE( CGizmoEvents::Data( events.dragged )->snapped && Near( CGizmoEvents::Data( events.dragged )->delta.translation.x, 0.5f, 1e-5f ) );
        ASSERT_TRUE( 3 == events.dragged.count );
        ASSERT_TRUE( Button( controller, target, false, Ctrl ) );
        ASSERT_TRUE( Near( CGizmoEvents::Data( events.ended )->delta.translation.x, 0.5f, 1e-5f ) );

        // angles, and another modifier
        controller.SetTargetTransform( TPoint( 0.0f, 0.0f, 0.0f ), TQuaternion() );
        controller.SetMode( TGizmo::GIZMOMODE_ROTATE );
        controller.SetSnapModifier( (UInt32) INPUT::KEYMOD_SHIFT );
        const Float32 s = controller.GetGizmo().GetScale();
        const Float32 c = 0.70710678f;
        ASSERT_TRUE( Button( controller, Project( controller.GetCamera(), c * s, c * s ), true ) );
        const Float32 angle = 0.78539816f + 0.58f;      // 33 degrees on
        ASSERT_TRUE( Move( controller, Project( controller.GetCamera(), cosf( angle ) * s, sinf( angle ) * s ), LeftHeld, (UInt32) INPUT::KEYMOD_SHIFT ) );
        ASSERT_TRUE( Near( CGizmoEvents::Data( events.dragged )->delta.angle, HalfPi / 3.0f, 1e-4f ) );
        ASSERT_TRUE( Move( controller, Project( controller.GetCamera(), cosf( angle ) * s, sinf( angle ) * s ), LeftHeld, Ctrl ) );
        ASSERT_TRUE( Near( CGizmoEvents::Data( events.dragged )->delta.angle, 0.58f, 0.03f ) );
        ASSERT_TRUE( controller.CancelDrag() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCancelAndKeys( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: Escape undoes the drag, takes the rest of the press, and the next drag works" )
    try
    {
        TController controller;
        Prepare( controller );
        CGizmoEvents events( controller );
        const SPixel grab = OnArrowX( controller );
        const SPixel target = Project( controller.GetCamera(), 3.0f, 0.0f );

        // without a drag Escape is not the gizmo's
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_ESCAPE, true ) );

        ASSERT_TRUE( Button( controller, grab, true ) );
        ASSERT_TRUE( Move( controller, target, LeftHeld ) );
        ASSERT_TRUE( controller.GetGizmo().GetPivot().x > 1.0f );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_ESCAPE, true ) );
        ASSERT_FALSE( controller.IsDragging() );
        ASSERT_TRUE( 1 == events.cancelled.count && 0 == events.ended.count );
        const TController::TGizmoDrag* drag = CGizmoEvents::Data( events.cancelled );
        ASSERT_TRUE( !drag->changed && 0.0f == drag->delta.translation.x && 0.0f == drag->pivot.x && TGizmo::GIZMOHANDLE_TRANSLATE_X == drag->handle );
        ASSERT_TRUE( 0.0f == controller.GetGizmo().GetPivot().x );
        // the button is still held
        ASSERT_TRUE( Move( controller, grab, LeftHeld ) );
        ASSERT_TRUE( Button( controller, grab, false ) );
        ASSERT_TRUE( 1 == events.dragged.count && 0 == events.ended.count );

        ASSERT_TRUE( Button( controller, grab, true ) );
        ASSERT_TRUE( Button( controller, target, false ) );
        ASSERT_TRUE( 2 == events.started.count && 1 == events.ended.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: A lost capture, a lost release, a change of mode, disabling and a handler of its events cancel the drag" )
    try
    {
        TController controller;
        Prepare( controller );
        CGizmoEvents events( controller );
        const SPixel grab = OnArrowX( controller );
        const SPixel target = Project( controller.GetCamera(), 3.0f, 0.0f );

        ASSERT_TRUE( Button( controller, grab, true ) );
        controller.OnPointerCaptureLost();
        ASSERT_TRUE( !controller.IsDragging() && 1 == events.cancelled.count );
        // the next release is not taken: its press is gone with the capture
        ASSERT_FALSE( Button( controller, grab, false ) );

        ASSERT_TRUE( Button( controller, grab, true ) );
        ASSERT_FALSE( Move( controller, target, 0 ) );
        ASSERT_TRUE( !controller.IsDragging() && 2 == events.cancelled.count && 0.0f == controller.GetGizmo().GetPivot().x );

        ASSERT_TRUE( Button( controller, grab, true ) );
        controller.SetMode( TGizmo::GIZMOMODE_ROTATE );
        ASSERT_TRUE( !controller.IsDragging() && 3 == events.cancelled.count );
        ASSERT_TRUE( Button( controller, grab, false ) );
        controller.SetMode( TGizmo::GIZMOMODE_TRANSLATE );

        ASSERT_TRUE( Button( controller, grab, true ) );
        controller.SetEnabled( false );
        ASSERT_TRUE( !controller.IsDragging() && 4 == events.cancelled.count );
        controller.SetEnabled( true );
        ASSERT_FALSE( controller.CancelDrag() );
        ASSERT_TRUE( 4 == events.cancelled.count && 4 == events.started.count );

        {
            CCancellingObserver canceller( controller, TController::GizmoDraggedEvent );
            ASSERT_TRUE( Button( controller, grab, true ) );
            ASSERT_TRUE( Move( controller, target, LeftHeld ) );
            ASSERT_TRUE( !controller.IsDragging() && 5 == events.cancelled.count );
            ASSERT_TRUE( Button( controller, target, false ) );

            // cancelled by the last step of the release: no end after that
            ASSERT_TRUE( Button( controller, grab, true ) );
            ASSERT_TRUE( Button( controller, target, false ) );
            ASSERT_TRUE( !controller.IsDragging() && 6 == events.cancelled.count );
        }
        ASSERT_TRUE( 0 == events.ended.count && 6 == events.started.count );
        ASSERT_TRUE( 0.0f == controller.GetGizmo().GetPivot().x );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: W, E and Q pick translate, rotate and off; with Ctrl, during a drag or switched off the keys change nothing" )
    try
    {
        TController controller;
        Prepare( controller );
        CGizmoEvents events( controller );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_E, true ) );
        ASSERT_TRUE( TGizmo::GIZMOMODE_ROTATE == controller.GetMode() && 1 == events.settings.count );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_Q, true ) );
        ASSERT_TRUE( TGizmo::GIZMOMODE_OFF == controller.GetMode() );
        GEOMETRY::CDebugDrawList list;
        controller.BuildDrawList( list, 0, 0 );
        ASSERT_TRUE( list.IsEmpty() );
        ASSERT_FALSE( Button( controller, OnArrowX( controller ), true ) );
        ASSERT_FALSE( Button( controller, OnArrowX( controller ), false ) );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_W, true ) );
        ASSERT_TRUE( TGizmo::GIZMOMODE_TRANSLATE == controller.GetMode() && 3 == events.settings.count );
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_E, true, Ctrl ) );
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_F, true ) );
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_E, false ) );
        ASSERT_TRUE( TGizmo::GIZMOMODE_TRANSLATE == controller.GetMode() );

        ASSERT_TRUE( Button( controller, OnArrowX( controller ), true ) );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_E, true ) );
        ASSERT_TRUE( Key( controller, INPUT::KEYCODE_X, true, Ctrl ) );
        ASSERT_TRUE( controller.IsDragging() && TGizmo::GIZMOMODE_TRANSLATE == controller.GetMode() && TGizmo::GIZMOSPACE_WORLD == controller.GetSpace() );
        ASSERT_TRUE( controller.CancelDrag() );

        controller.SetKeyShortcutsEnabled( false );
        ASSERT_FALSE( Key( controller, INPUT::KEYCODE_E, true ) );
        ASSERT_TRUE( TGizmo::GIZMOMODE_TRANSLATE == controller.GetMode() && 3 == events.settings.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestInAViewport( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: In a chain the controllers behind get what is beside the handles, and nothing of a drag" )
    try
    {
        TController gizmo;
        CBehindController behind;
        GUI::CViewportControllerChain chain;
        ASSERT_TRUE( chain.Add( &gizmo ) && chain.Add( &behind ) );
        chain.OnSurfaceResized( Width, Height );
        CGizmoEvents events( gizmo );
        const SPixel grab = OnArrowX( gizmo );
        const SPixel target = Project( gizmo.GetCamera(), 3.0f, 1.0f );

        Move( chain, Beside() );
        Button( chain, Beside(), true );
        Move( chain, grab, LeftHeld );          // a drag of the camera over the gizmo
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_NONE == gizmo.GetHoveredHandle() );
        Button( chain, grab, false );
        ASSERT_TRUE( 2 == behind.moves && 1 == behind.downs && 1 == behind.ups && 0 == events.started.count );

        ASSERT_TRUE( Move( chain, grab ) );
        ASSERT_TRUE( Button( chain, grab, true ) );
        ASSERT_TRUE( Move( chain, target, LeftHeld ) );
        ASSERT_TRUE( Wheel( chain ) );
        ASSERT_TRUE( Key( chain, INPUT::KEYCODE_ESCAPE, true ) );
        ASSERT_TRUE( Move( chain, Beside(), LeftHeld ) );
        ASSERT_TRUE( Button( chain, Beside(), false ) );
        ASSERT_TRUE( 2 == behind.moves && 1 == behind.downs && 1 == behind.ups && 0 == behind.keys && 0 == behind.wheels );
        ASSERT_TRUE( 1 == events.started.count && 1 == events.cancelled.count && 0 == events.ended.count );

        // after the release the events reach the controller behind again
        ASSERT_FALSE( Move( chain, Beside() ) );
        Wheel( chain );
        Key( chain, INPUT::KEYCODE_ESCAPE, true );
        ASSERT_TRUE( 3 == behind.moves && 1 == behind.wheels && 1 == behind.keys );

        // a controller taken out of the chain during a drag lost the capture
        ASSERT_TRUE( Button( chain, grab, true ) );
        ASSERT_TRUE( chain.Remove( &gizmo ) );
        ASSERT_TRUE( !gizmo.IsDragging() && 2 == events.cancelled.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Gizmo controller: In a viewport form the pointer drags the gizmo, Escape and a lost capture cancel it" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CViewportForm form( context );
        ASSERT_TRUE( form.Build() );
        TController gizmo;
        CBehindController behind;
        GUI::CViewportControllerChain chain;
        ASSERT_TRUE( chain.Add( &gizmo ) && chain.Add( &behind ) );
        form.SetController( &chain );
        context->RenderFrame( 16 );
        const GUI::CRect rect = form.GetSurfaceRect();
        ASSERT_TRUE( rect.width > 0 && (UInt32) rect.width == gizmo.GetCamera().GetSurfaceWidth() && (UInt32) rect.height == gizmo.GetCamera().GetSurfaceHeight() );
        CGizmoEvents events( gizmo );
        const SPixel grab = OnArrowX( gizmo );
        const SPixel target = Project( gizmo.GetCamera(), 2.5f, 0.0f );
        const Float32 expected = 2.5f - 0.75f * gizmo.GetGizmo().GetScale();
        const Float32 tolerance = 0.05f;

        context->InjectMouseMove( rect.left + grab.x, rect.top + grab.y );
        ASSERT_TRUE( TGizmo::GIZMOHANDLE_TRANSLATE_X == gizmo.GetHoveredHandle() );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( rect.left + target.x, rect.top + target.y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 1 == events.started.count && 1 == events.dragged.count && 1 == events.ended.count && 0 == events.cancelled.count );
        ASSERT_TRUE( Near( CGizmoEvents::Data( events.ended )->delta.translation.x, expected, tolerance ) );
        ASSERT_TRUE( 0 == behind.downs && 0 == behind.ups );

        gizmo.SetTargetTransform( TPoint( 0.0f, 0.0f, 0.0f ), TQuaternion() );
        context->InjectMouseMove( rect.left + grab.x, rect.top + grab.y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( rect.left + target.x, rect.top + target.y );
        context->InjectKey( INPUT::KEYCODE_ESCAPE, true, 0 );
        context->InjectKey( INPUT::KEYCODE_ESCAPE, false, 0 );
        ASSERT_TRUE( 1 == events.cancelled.count && !gizmo.IsDragging() && 0.0f == gizmo.GetGizmo().GetPivot().x );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 1 == events.ended.count && 0 == behind.ups );

        context->InjectMouseMove( rect.left + grab.x, rect.top + grab.y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        ASSERT_TRUE( gizmo.IsDragging() );
        context->CancelPointerCapture( "test" );
        ASSERT_TRUE( !gizmo.IsDragging() && 2 == events.cancelled.count );
        form.SetController( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformGuiTransformGizmoControllerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.TransformGizmoController" );

    TestCameraAndHover();
    TestDragging();
    TestCancelAndKeys();
    TestInAViewport();
}

/*-------------------------------------------------------------------------*/
