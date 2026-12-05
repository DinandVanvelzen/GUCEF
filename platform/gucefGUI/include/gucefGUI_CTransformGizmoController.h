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

#ifndef GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#define GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#include "gucefGEOMETRY_CTTransformGizmo.h"
#define GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H
#endif /* GUCEF_GEOMETRY_CTTRANSFORMGIZMO_H ? */

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

#ifndef GUCEF_GUI_SVIEWPORTCAMERA_H
#include "gucefGUI_SViewportCamera.h"
#define GUCEF_GUI_SVIEWPORTCAMERA_H
#endif /* GUCEF_GUI_SVIEWPORTCAMERA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The viewport controller of a translate / rotate gizmo (GEOMETRY::CTTransformGizmo): it turns the pointer and the keys of a
 *  surface into gizmo calls and tells what the user did with events. It draws nothing: BuildDrawList() describes the handles
 *  for a renderer. Put it in front of the tool and the camera controllers of a CViewportControllerChain.
 *
 *  What the application gives it
 *    - the camera (SetCamera()), again whenever it moved; the surface size also arrives through OnSurfaceResized();
 *    - the transform of what is edited (SetTargetTransform()), which is refused during a drag;
 *    - the mode, the space and the snap steps.
 *
 *  Input
 *    - Without a button held the handle under the pointer is highlighted, and the move is taken while there is one.
 *    - The left button on a handle starts a drag, the release commits it. Other presses, and presses beside the handles,
 *      are left to the controllers behind it.
 *    - Escape or a lost pointer capture cancels the drag: the transform is that of its start again. The release of the
 *      button that follows an Escape is taken as well.
 *    - While the snap modifier (Ctrl by default) is held the drag snaps to the steps; pressing or letting go of it applies
 *      at once.
 *    - Keys (SetKeyShortcutsEnabled()), without Ctrl, Alt or Meta: W translate, E rotate, Q off, X toggles local and world.
 *      During a drag they are taken and ignored, as is the wheel.
 *
 *  Events (TGizmoDragEventData for the drag events). Every started drag ends with exactly one of GizmoDragEndedEvent and
 *  GizmoDragCancelledEvent. The delta is always relative to the start of the drag, not to the previous event, so the
 *  application applies it to the transform it had when GizmoDragStartedEvent came. All events come on the thread that
 *  passes the input in. A handler may call the controller; it must not destroy it.
 */
class GUCEF_GUI_PUBLIC_CPP CTransformGizmoController : public CIViewportController ,
                                                       public CORE::CNotifier
{
    public:

    static const CORE::CEvent GizmoDragStartedEvent;        /**< a handle was grabbed; TGizmoDragEventData */
    static const CORE::CEvent GizmoDraggedEvent;            /**< the delta of the drag changed; TGizmoDragEventData */
    static const CORE::CEvent GizmoDragEndedEvent;          /**< the drag is committed; TGizmoDragEventData */
    static const CORE::CEvent GizmoDragCancelledEvent;      /**< the drag is undone (Escape, capture lost, CancelDrag()); TGizmoDragEventData */
    static const CORE::CEvent GizmoSettingsChangedEvent;    /**< the mode or the space changed, by a key or a setter; no data */

    static void RegisterEvents( void );

    typedef GEOMETRY::CTTransformGizmo< Float32 > TGizmo;

    /** The data of the drag events */
    struct GUCEF_GUI_PUBLIC_CPP SGizmoDrag
    {
        TGizmo::EHandle handle;
        TGizmo::EMode mode;
        TGizmo::ESpace space;
        TGizmo::SDelta delta;                       /**< since the start of the drag; none for a started or cancelled drag */
        MATH::CTPoint3D< Float32 > pivot;           /**< of the gizmo with the delta applied */
        MATH::CTQuaternion< Float32 > orientation;  /**< of the gizmo with the delta applied */
        bool snapped;                               /**< the snap modifier was held */
        bool changed;                               /**< the delta moves or rotates something */

        SGizmoDrag( void );
    };
    typedef struct SGizmoDrag TGizmoDrag;
    typedef CORE::CTCloneableObj< TGizmoDrag > TGizmoDragEventData;

    CTransformGizmoController( void );

    virtual ~CTransformGizmoController() GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Camera and target
     */

    /** The camera the pointer is seen with; a camera without a surface size keeps the size that is known */
    void SetCamera( const TViewportCamera& camera );

    const TViewportCamera& GetCamera( void ) const;

    /** Pivot and orientation of what is edited; false (unchanged) during a drag */
    bool SetTargetTransform( const MATH::CTPoint3D< Float32 >& pivot, const MATH::CTQuaternion< Float32 >& orientation );

    /*
     *  Settings
     */

    /** A controller that is disabled shows nothing and takes no input; disabling cancels a drag */
    void SetEnabled( bool enabled );

    bool GetEnabled( void ) const;

    /** Translate, rotate or off; changing the mode cancels a drag */
    void SetMode( TGizmo::EMode mode );

    TGizmo::EMode GetMode( void ) const;

    /** World or local axes; false (unchanged) during a drag */
    bool SetSpace( TGizmo::ESpace space );

    TGizmo::ESpace GetSpace( void ) const;

    bool ToggleSpace( void );

    /** The steps of a snapped drag: a distance and an angle in radians; 0 does not snap. Defaults: 0.01 and 15 degrees */
    void SetSnapSteps( Float32 translationStep, Float32 angleStep );

    Float32 GetTranslationSnapStep( void ) const;

    Float32 GetAngleSnapStep( void ) const;

    /** The modifiers (INPUT::KEYMOD_ bits) that snap while one of them is held, KEYMOD_CTRL by default; KEYMOD_NONE: no snapping */
    void SetSnapModifier( UInt32 modifiers );

    UInt32 GetSnapModifier( void ) const;

    /** The W, E, Q and X keys; on by default */
    void SetKeyShortcutsEnabled( bool enabled );

    bool GetKeyShortcutsEnabled( void ) const;

    /** The size of the gizmo as a fraction of the view height at the depth of the pivot */
    void SetScreenFraction( Float32 fraction );

    void SetColours( const TGizmo::SColours& colours );

    /*
     *  State
     */

    const TGizmo& GetGizmo( void ) const;

    bool IsDragging( void ) const;

    TGizmo::EHandle GetHoveredHandle( void ) const;

    TGizmo::EHandle GetActiveHandle( void ) const;

    /** Cancels the drag that runs (GizmoDragCancelledEvent); false when there is none */
    bool CancelDrag( void );

    /** Appends the handles to 'list'; nothing when disabled or off. See TGizmo::GetDrawListSizes() for what to reserve */
    void BuildDrawList( GEOMETRY::CDebugDrawList& list, UInt8 layer, UInt8 flags ) const;

    /** Whether what BuildDrawList() adds changed since the previous call of this function */
    bool ConsumeChanged( void );

    /*
     *  CIViewportController
     */

    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSurfaceResized( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool GetPointerRay( GEOMETRY::CTRay3D< Float32 >& ray ) const;
    void SetPointer( Int32 x, Int32 y, UInt32 modifiers );
    void UpdateHover( void );
    void SetHover( TGizmo::EHandle handle );
    void SolveDrag( void );
    void CommitDrag( void );
    void NotifyDrag( const CORE::CEvent& eventId, TGizmo::EHandle handle, const TGizmo::SDelta& delta );

    CTransformGizmoController( const CTransformGizmoController& src );
    CTransformGizmoController& operator=( const CTransformGizmoController& src );

    private:

    TGizmo m_gizmo;
    TViewportCamera m_camera;
    TGizmo::SDelta m_toldDelta;     /**< the delta of the drag as the observers know it */
    Float32 m_translationStep;
    Float32 m_angleStep;
    UInt32 m_snapModifier;
    Int32 m_pointerX;
    Int32 m_pointerY;
    bool m_pointerKnown;
    bool m_snapHeld;
    bool m_swallowRelease;          /**< the press of the left button was taken, its release is too */
    bool m_enabled;
    bool m_shortcutsEnabled;
    bool m_changed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H ? */
