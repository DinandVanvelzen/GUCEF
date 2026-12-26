/*
 *  AssetWorkbenchLib: the weight paint brush of the 3D view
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

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H
#define ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#include "gucefGUI_CIViewportController.h"
#define GUCEF_GUI_CIVIEWPORTCONTROLLER_H
#endif /* GUCEF_GUI_CIVIEWPORTCONTROLLER_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_MATH_CTMATRIX4D_H
#include "gucefMATH_CTMatrix4D.h"
#define GUCEF_MATH_CTMATRIX4D_H
#endif /* GUCEF_MATH_CTMATRIX4D_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#include "AssetWorkbenchLib_CStageDebugOverlayHolder.h"
#define ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADER_H
#include "AssetWorkbenchLib_CAssetLoader.h"
#define ASSETWORKBENCHLIB_CASSETLOADER_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADER_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#include "AssetWorkbenchLib_CRigPoseTester.h"
#define ASSETWORKBENCHLIB_CRIGPOSETESTER_H
#endif /* ASSETWORKBENCHLIB_CRIGPOSETESTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H
#include "AssetWorkbenchLib_CWeightPaintBuffer.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTBUFFER_H ? */

#ifndef ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#include "AssetWorkbenchLib_CWeightPaintSurface.h"
#define ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H
#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTSURFACE_H ? */

#ifndef ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#include "AssetWorkbenchLib_SWeightBrushSettings.h"
#define ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_SWEIGHTBRUSHSETTINGS_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CIWorkbenchStage;
class COrbitController;
class CModelView;
class CRigSelection;
class CRigEditSession;
class CJointEditTool;
class CWeightPaintPrepareJob;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Weight painting in the 3D view and the deformation test, for a
 *  GUI::CViewportControllerChain before the joint pick tool and the camera. It works on the rig edit session that runs:
 *
 *  - Start() shows the heat map of the selected joint and prepares the surface of the model on a thread of a pool (shown with
 *    progress when it takes long). The joint edit gizmo rests while the tool is on.
 *  - The left button down on the model paints: dabs along the way of the pointer, a quarter of the radius apart, on the selected
 *    (primary) joint. Beside the model, or with Alt, the button orbits the camera. Shift smooths, Ctrl turns add into
 *    subtract and back. A click on the model while no joint is selected picks the strongest joint there.
 *  - The release commits the stroke: the absolute weights of the vertices it changed, as paintWeights operations of one step of
 *    the history (one undo takes the stroke back).
 *  - Keys: [ and ] the radius, Shift+[ and Shift+] the strength, B picks the strongest joint under the pointer, M the next mode,
 *    Esc drops the stroke under way, else ends painting. Ctrl+wheel the radius, Shift+wheel the strength.
 *  - The dabs of a pointer move are made in Update() within a time budget per frame, so the interface keeps answering on a big
 *    mesh; a stroke that ends makes what is left of them first.
 *  - A brush ring on the surface shows where and how large: red add, blue subtract, green smooth, yellow set; the inner ring is
 *    half the radius.
 *  - ApplyTest() bends, twists or stretches the selected joint or its chain (CRigPoseTester); painting then picks the posed
 *    surface.
 *
 *  Every step is also a function, so the rig console command and tests do what the pointer does. Coordinates are in the space of
 *  the model. Use it on the thread of the renderer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWeightPaintTool : public CORE::CObservingNotifier
                                                    , public GUI::CIViewportController
{
    public:

    /** The state, the settings, the joint, the instruction or the test pose changed */
    static const CORE::CEvent StateChangedEvent;
    /** A stroke was committed; GetLastStrokeSummary() */
    static const CORE::CEvent StrokeCommittedEvent;
    static void RegisterEvents( void );

    /** The draw list layer of the brush ring */
    enum { CursorLayer = 4 };
    /** The time Update() spends on the dabs of a stroke in a frame, in milliseconds; at least one dab is made */
    enum { DabBudgetInMs = 12 };

    enum EState
    {
        STATE_OFF = 0       ,
        STATE_PREPARING     ,   /**< the surface of the model is being built on a thread of a pool */
        STATE_PAINTING
    };

    /** What the work took, for measurements */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SStatistics
    {
        public:

        UInt32 dabs;                /**< made since Start() */
        UInt32 strokes;             /**< committed since Start() */
        UInt32 lastDabVertices;     /**< the welded vertices of the area of the last dab */
        UInt32 lastStrokeVertices;  /**< the vertices the last stroke changed */
        Float64 prepareInMs;        /**< building the surface (on its thread) */
        Float64 lastDabInMs;        /**< one dab: area, weights and display */
        Float64 maxDabInMs;
        Float64 lastFlushInMs;      /**< writing the changes into the vertex buffers */
        Float64 maxFlushInMs;
        Float64 lastCommitInMs;     /**< the end of a stroke: the operations applied */
        Float64 maxUpdateInMs;      /**< the longest Update() */

        SStatistics( void );
    };

    typedef CWeightPaintSurface::TPoint TPoint;
    typedef CWeightPaintSurface::TRay TRay;
    typedef GUCEF::vector< TPoint > TPointVector;

    /** None of them is owned; 'activity' may be NULL */
    CWeightPaintTool( CIWorkbenchStage& stage, const COrbitController& controller, CModelView& model, CRigSelection& selection,
                      CRigEditSession& session, CJointEditTool& jointEdit, GUI::CActivityService* activity );
    virtual ~CWeightPaintTool() GUCEF_VIRTUAL_OVERRIDE;

    void SetJobRegistry( CWorkbenchJobRegistry* registry );

    /** Starts painting on the session that runs; false with the reason (no session, a model without skin weights, ...) */
    bool Start( CORE::CString& problem );

    /** Ends painting: a stroke under way is dropped, the test pose reset, the view back to shaded (with the painted weights) */
    void Stop( void );

    EState GetState( void ) const;
    bool IsActive( void ) const;
    bool IsReady( void ) const;

    /** What to do next, for the view; empty while off */
    CORE::CString GetInstruction( void ) const;

    /** Why the last operation did not work (a stroke that was not committed, a preparation that failed) */
    const CORE::CString& GetProblem( void ) const;

    const SWeightBrushSettings& GetSettings( void ) const;
    /** The settings of the strokes to come; a radius of 0 takes the default of the model */
    void SetSettings( const SWeightBrushSettings& settings );

    /** The radius a model gets by default, and the range of it; 0 while the surface is not there */
    Float32 GetDefaultRadius( void ) const;
    Float32 GetMinimumRadius( void ) const;
    Float32 GetMaximumRadius( void ) const;

    /** The joint that is painted: the primary selected joint; empty for none */
    CORE::CString GetBone( void ) const;
    /** Selects the joint to paint; false for a name that is not a joint of the skin */
    bool SetBone( const CORE::CString& name, CORE::CString& problem );
    /** The joints of the skin that is painted */
    void GetBoneNames( CORE::CString::StringVector& names ) const;

    /** One stroke of one dab at the point of the surface nearest to 'point' */
    bool DabAt( const TPoint& point, UInt32 modifiers, CORE::CString& message );

    /** One stroke along the points (each taken to the nearest point of the surface), dabs a quarter of the radius apart */
    bool StrokeAlong( const TPointVector& points, UInt32 modifiers, CORE::CString& message );

    /** Starts a stroke at a point of the surface of the viewport, as the left button does; false when the model is not under it */
    bool BeginStrokeAt( Int32 surfaceX, Int32 surfaceY, UInt32 modifiers );
    /** The pointer moved on: the dabs follow in Update() */
    void MoveStrokeTo( Int32 surfaceX, Int32 surfaceY );
    /** Makes what is left of the stroke and commits it; false with the reason when nothing was committed */
    bool EndStroke( CORE::CString& message );
    /** Drops the stroke under way: the weights go back to what they were at its start */
    void CancelStroke( void );
    bool IsStroking( void ) const;

    /** Selects the strongest joint of the vertex nearest to a point of the surface of the viewport, or of the model */
    bool PickBoneAtSurface( Int32 surfaceX, Int32 surfaceY, CORE::CString& message );
    bool PickBoneAt( const TPoint& point, CORE::CString& message );

    /** The weight of the painted joint at the vertex nearest to a point; false while not ready or without a joint */
    bool GetWeightAt( const TPoint& point, Float32& weight, UInt32& vertex ) const;

    /** The point of the surface of the viewport where a point of the model is seen; false when it is not in the 3D view */
    bool GetSurfacePoint( const TPoint& modelPoint, Int32& surfaceX, Int32& surfaceY ) const;

    /** A point of the model under a point of the surface of the viewport */
    bool PickModel( Int32 surfaceX, Int32 surfaceY, CWeightPaintSurface::SHit& hit );

    /** Shows the brush ring at a point of the surface of the viewport, as a pointer move does */
    void HoverAt( Int32 surfaceX, Int32 surfaceY );

    /*
     *  The test strip
     */

    /** Poses the selected joint (or its chain) for a test; false with the reason */
    bool ApplyTest( const CRigPoseTester::SSettings& settings, CORE::CString& problem );
    void ResetTest( void );
    const CRigPoseTester& GetTester( void ) const;

    /** Per frame, before the stage renders: the preparation, the dabs of the stroke, the display and the brush ring */
    void Update( void );

    /** Takes the brush out of the stage: before the scene manager of the stage is cleared */
    void Shutdown( void );

    const SStatistics& GetStatistics( void ) const;
    const CORE::CString& GetLastStrokeSummary( void ) const;
    const CWeightPaintSurface* GetSurface( void ) const;
    const CWeightPaintBuffer& GetBuffer( void ) const;
    /** What was drawn last */
    const GEOMETRY::CDebugDrawList& GetDrawList( void ) const;

    /*
     *  GUI::CIViewportController
     */
    virtual void OnPointerMove( Int32 x, Int32 y, UInt32 buttonStates, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerButton( Int32 x, Int32 y, GUI::TMouseButton button, bool pressed, UInt32 clickCount, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnWheel( Int32 x, Int32 y, Int32 delta, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnKey( INPUT::KeyCode keyCode, bool pressed, UInt32 modifiers ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPointerCaptureLost( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSurfaceResized( UInt32 width, UInt32 height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CWeightPaintTool > TEventCallback;

    /** A point of the way of the pointer that waits for its dabs */
    struct SPending
    {
        Int32 x;
        Int32 y;
    };

    enum { PendingCapacity = 256 };

    void OnPrepared( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** Brings the weights and the display up to date with the session; false when painting cannot go on */
    bool Resync( void );
    bool IsOutOfDate( void ) const;
    /** The joints of the skin and the joint that is painted */
    void ReadBones( void );
    Int32 FindJoint( const CORE::CString& name ) const;
    Int32 FindParentJoint( UInt32 joint ) const;

    bool GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const;
    bool GetModelRay( Int32 surfaceX, Int32 surfaceY, TRay& ray ) const;
    /** The surface in the shape that is seen: refitted to the pose when it changed */
    void FollowPose( void );

    bool StartStroke( const CWeightPaintSurface::SHit& hit, UInt32 modifiers, CORE::CString& message );
    void MakeDab( const CWeightPaintSurface::SHit& hit );
    /** Dabs from the last point towards a point, a quarter of the radius apart */
    void DabTowards( const CWeightPaintSurface::SHit& hit );
    /** Makes the dabs of the waiting points within a time budget (0: all of them) */
    void ProcessPending( Float64 budgetInMs );
    void PushChanged( void );
    void FlushDisplay( void );
    bool Commit( CORE::CString& message );
    void DrawCursor( void );
    void SetNotice( const CORE::CString& notice );

    CWeightPaintTool( const CWeightPaintTool& src );
    CWeightPaintTool& operator=( const CWeightPaintTool& src );

    private:

    CIWorkbenchStage& m_stage;
    const COrbitController& m_controller;
    CModelView& m_model;
    CRigSelection& m_selection;
    CRigEditSession& m_session;
    CJointEditTool& m_jointEdit;
    CAssetLoader m_loader;
    TAssetLoadJobPtr m_jobPtr;
    CWeightPaintPrepareJob* m_job;                  /**< owned by m_jobPtr */
    EState m_state;
    CWeightPaintSurface* m_surface;
    CWeightPaintBuffer m_buffer;
    SWeightBrushSettings m_settings;
    CRigPoseTester m_tester;
    CORE::CString::StringVector m_boneNames;        /**< per joint of the skin */
    GUCEF::vector< Int32 > m_parentJoints;
    CORE::CString m_bone;
    CORE::CString m_problem;
    CORE::CString m_notice;                         /**< something to tell instead of the instruction */
    CORE::CString m_lastStroke;
    SStatistics m_statistics;
    UInt32 m_skin;
    UInt32 m_syncedRevision;
    UInt32 m_syncedStructure;
    UInt32 m_syncedBuild;
    bool m_committing;
    // the stroke
    SPending m_pending[ PendingCapacity ];
    UInt32 m_pendingFirst;
    UInt32 m_pendingCount;
    bool m_stroking;
    bool m_strokeByPointer;
    Float32 m_lastX;                                /**< of the last dab on the surface of the viewport */
    Float32 m_lastY;
    TPoint m_lastPoint;
    // the pointer
    Int32 m_pointerX;
    Int32 m_pointerY;
    UInt32 m_modifiers;
    bool m_pointerKnown;
    bool m_orbiting;
    bool m_poseStale;
    bool m_cursorStale;
    bool m_hasHit;
    CWeightPaintSurface::SHit m_hit;                /**< under the pointer, or of the last dab */
    UInt32 m_surfaceWidth;
    UInt32 m_surfaceHeight;
    Float32 m_cursorCamera[ 7 ];                    /**< the camera the ring was placed for */
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > m_boneOffsets; /**< per joint of the skin, for the posed surface */
    CStageDebugOverlayHolder m_overlay;
    GEOMETRY::CDebugDrawList m_list;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWEIGHTPAINTTOOL_H ? */
