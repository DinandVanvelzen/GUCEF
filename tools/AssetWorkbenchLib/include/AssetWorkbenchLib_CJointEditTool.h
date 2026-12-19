/*
 *  AssetWorkbenchLib: moving the joints of a rig in the 3D view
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

#ifndef ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#define ASSETWORKBENCHLIB_CJOINTEDITTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#include "gucefGUI_CTransformGizmoController.h"
#define GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H
#endif /* GUCEF_GUI_CTRANSFORMGIZMOCONTROLLER_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#include "AssetWorkbenchLib_CStageDebugOverlayHolder.h"
#define ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#include "AssetWorkbenchLib_CRigEditSession.h"
#define ASSETWORKBENCHLIB_CRIGEDITSESSION_H
#endif /* ASSETWORKBENCHLIB_CRIGEDITSESSION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The joint editing of the 3D view, for a GUI::CViewportControllerChain before the joint pick tool and the camera: a transform
 *  gizmo (GUI::CTransformGizmoController, W move, E rotate, Q off, X local or world, Ctrl snaps, Esc cancels a drag) on the
 *  primary selected joint, and what a drag does with it, by the mode of the rig edit session:
 *
 *  - Pose: the bone of the displayed skeleton is controlled by hand: the mesh deforms by its skinning and the children follow.
 *    Nothing is recorded; ResetPose() puts every bone back in its rest pose.
 *  - Bind: while dragging, the joint moves in the rest pose of the displayed skeleton (its children keep their place unless
 *    they follow) and the mesh stays where it is; the release commits a setBind operation to the session. The gizmo is orange.
 *
 *  The model the session edits is shown as the cooker makes it: after the start of the session and after every change of
 *  its scene (a commit, undo, redo) the mesh and the skeleton are built from the scene with the in-memory build of the
 *  registered cooker of the target of the window (CIAssetCooker::BuildInMemory()), the materials of the model that was shown are
 *  used for it (the model view holds that model until ReleaseDisplay()). The built mesh stays shown after the session ends, until ReleaseDisplay() (another asset is opened).
 *
 *  Coordinates of the edit functions are in the space of the model (the content node of the stage), the space of the scene
 *  of the session. Use it on the thread of the renderer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CJointEditTool : public CORE::CObservingNotifier
                                                  , public GUI::CIViewportController
{
    public:

    /** A joint moved (a pose, a preview or a commit) or the display was rebuilt: the inspector follows */
    static const CORE::CEvent JointEditedEvent;

    static void RegisterEvents( void );

    /** The draw list layer of the gizmo */
    enum { GizmoLayer = 1 };

    CJointEditTool( CIWorkbenchStage& stage, const COrbitController& controller, CModelView& model, CRigSelection& selection, CRigEditSession& session );

    virtual ~CJointEditTool() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The cook target of the window the tool works for ("ogre" by default): the cooker of that target builds the model that is
     *  shown. A model that was built stays with the cooker that built it until it is replaced
     */
    void SetCookTarget( const CORE::CString& cookTarget );
    const CORE::CString& GetCookTarget( void ) const;

    /** Takes the gizmo out of the stage and lets go of what was built: before the scene manager of the stage is cleared */
    void Shutdown( void );

    /** Lets go of the mesh built for the session; call after the model view let go of it (another asset is shown) */
    void ReleaseDisplay( void );

    /** Whether the shown model is one this tool built */
    bool IsDisplayBuilt( void ) const;

    /**
     *  Builds the shown model from the scene of the session (see above); keeps the camera, the selection and the skeleton
     *  settings. False with the reason
     */
    bool RebuildDisplay( CORE::CString& problem );

    /**
     *  Builds the shown model from the scene of the session when it was not built from the scene as it is now (the session
     *  started, or its scene changed); true when the display is up to date. The tool does this when the session tells it; an
     *  observer of the session that needs the display calls it, whichever of them is told first
     */
    bool SyncDisplay( CORE::CString& problem );

    /**
     *  The skin weights of the shown model, for the heat map and weight painting: the skin weight display of the model view,
     *  bound to the scene of the session with its weights. While it is there, changes of the session that only change weights do
     *  not build the model again: SyncDisplay() gives the display the new weights. False with the reason
     */
    bool BindWeightDisplay( CORE::CString& problem );

    /** The mesh of the scene of the session that is shown, and the skin of it; false while the display is not built or has no skin */
    bool GetDisplayedSkin( UInt32& mesh, UInt32& skin ) const;

    /** While suspended the gizmo is off and takes no input (another tool has the view) */
    void SetSuspended( bool suspended );
    bool IsSuspended( void ) const;

    /** How often the shown model was built from the scene */
    UInt32 GetBuildCount( void ) const;

    /** Shows the scene the session started from (the changes that were not saved are dropped): before the session ends unsaved */
    bool ShowBaseScene( CORE::CString& problem );

    /** Per frame, before the stage renders: the gizmo follows the camera and the selection */
    void Update( void );

    /*
     *  Edits, in the space of the model; pose or bind by the mode of the session
     */

    /** Moves a joint by a distance; in bind mode a setBind operation */
    bool MoveJoint( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& delta, CORE::CString& message );

    /** Turns a joint about its origin, around an axis of the model, by degrees */
    bool RotateJoint( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& axis, Float32 degrees, CORE::CString& message );

    /** Puts a joint at a position of the model; its rotation stays */
    bool SetJointModelPosition( const CORE::CString& joint, const MATH::CTVector3D< Float32 >& position, CORE::CString& message );

    /** Gives a joint a position and a rotation relative to its parent (in its rest pose in bind mode, in the pose in pose mode); NULL keeps that part */
    bool SetJointLocal( const CORE::CString& joint, const MATH::CTVector3D< Float32 >* position, const MATH::CTQuaternion< Float32 >* rotation, CORE::CString& message );

    /**
     *  An edit of the Joint page of the inspector: "Joint/Pose@Position", "Joint/Pose@Rotation" (pose mode),
     *  "Joint/Bind@Position", "Joint/Bind@Rotation", "Joint/Bind@ModelPosition" (bind mode); values "x, y, z" (rotations in
     *  degrees around X, Y and Z). False for another path or a value that cannot be read
     */
    bool ApplyJointProperty( const CORE::CString& path, const CORE::CString& value, CORE::CString& message );

    /** The paths of the Joint page that can be edited in the mode of the session */
    void GetEditableJointProperties( CORE::CString::StringVector& paths ) const;

    /** Every bone back in its rest pose */
    void ResetPose( void );

    /** The number of bones that are posed by hand */
    UInt32 GetPosedBoneCount( void ) const;

    /** The names of the bones that are posed by hand, in name order */
    void GetPosedBones( CORE::CString::StringVector& bones ) const;

    /** Forgets which bones were posed by hand without moving them (they were keyed into a clip) */
    void ForgetPosedBones( void );

    /** Whether the children of a joint moved in bind mode follow it (false: they keep their place, the default) */
    void SetChildrenFollow( bool follow );
    bool GetChildrenFollow( void ) const;

    /** Where a joint is in the model now (as posed), and in its rest pose; false for an unknown joint */
    bool GetJointModelPosition( const CORE::CString& joint, MATH::CTVector3D< Float32 >& posed, MATH::CTVector3D< Float32 >& rest ) const;

    GUI::CTransformGizmoController& GetGizmo( void );

    /** What was drawn last */
    const GEOMETRY::CDebugDrawList& GetDrawList( void ) const;

    /** The pixel of the surface that the gizmo pivot is at, to drag it (tests, scripts); false when it is not in a view */
    bool GetGizmoSurfacePoint( Int32& x, Int32& y ) const;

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

    typedef CORE::CTEventHandlerFunctor< CJointEditTool > TEventCallback;

    /** A joint as it was when an edit started; a struct of plain values that are copied around */
    struct SBoneStart
    {
        CORE::CString name;
        MATH::CTTransform3D< Float32 > local;       /**< relative to the parent joint */
        MATH::CTTransform3D< Float32 > derived;     /**< relative to the model */
        bool manual;
    };
    typedef GUCEF::vector< SBoneStart > TBoneStartVector;

    void OnSessionEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnGizmoEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    bool IsEditing( void ) const;
    /** The joint of the skeleton definition of the model with this name; -1 for none */
    Int32 FindJoint( const CORE::CString& name ) const;

    /** Records the bone (and in bind mode its children) before an edit */
    bool BeginEdit( const CORE::CString& joint );

    /** Applies a delta (in the space of the model, the rotation about the joint) to the bone of the edit as it was at its start */
    void PreviewEdit( const MATH::CTVector3D< Float32 >& translation, const MATH::CTQuaternion< Float32 >& rotation );

    /** Ends the edit: in bind mode commits the setBind of the delta; false with the reason when it was skipped */
    bool CommitEdit( const MATH::CTVector3D< Float32 >& translation, const MATH::CTQuaternion< Float32 >& rotation, CORE::CString& message );

    /** Puts the bones of the edit back as they were */
    void CancelEdit( void );

    /** The joint of the edit at its start and its parent, in the space of the model: the rest pose of the scene in bind mode, the pose of the display in pose mode */
    bool GetEditFrames( MATH::CTVector3D< Float32 >& position, MATH::CTQuaternion< Float32 >& orientation, MATH::CTVector3D< Float32 >& parentPosition, MATH::CTQuaternion< Float32 >& parentOrientation, MATH::CTVector3D< Float32 >& parentScale ) const;

    bool BuildFromScene( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem );
    void ReleaseBuiltModel( void );
    void CopyMaterials( void );
    void ReleaseMaterialCopies( void );
    void SetGizmoColours( void );
    void PlaceGizmo( void );
    void Draw( void );
    bool GetPerspectiveView( UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const;
    bool ToViewPixel( Int32 surfaceX, Int32 surfaceY, Int32& viewX, Int32& viewY ) const;
    void ToModel( const GUI::CTransformGizmoController::TGizmoDrag& drag, MATH::CTVector3D< Float32 >& translation, MATH::CTQuaternion< Float32 >& rotation ) const;
    bool Forward( void );

    CJointEditTool( const CJointEditTool& src );
    CJointEditTool& operator=( const CJointEditTool& src );

    private:

    CIWorkbenchStage& m_stage;
    const COrbitController& m_controller;
    CModelView& m_model;
    CRigSelection& m_selection;
    CRigEditSession& m_session;
    GUI::CTransformGizmoController m_gizmo;
    CStageDebugOverlayHolder m_overlay;
    GEOMETRY::CDebugDrawList m_list;
    CORE::CDataNode m_built;                    /**< what the cooker built for the display, for its release */
    bool m_hasBuilt;
    CORE::CString m_cookTarget;                 /**< the cook target of the window: its cooker builds the display */
    CORE::CString m_builtTarget;                /**< the cook target of the cooker that built m_built */
    UInt32 m_builtRevision;
    UInt32 m_builtStructure;                    /**< the structure revision of the session the model was built from */
    Int32 m_builtMesh;                          /**< the mesh of the scene that is shown, -1 for none */
    Int32 m_builtSkin;                          /**< the skin of it, -1 for none */
    UInt32 m_boundBuild;                        /**< the build the weight display was bound for */
    bool m_suspended;
    UInt32 m_buildSerial;
    CORE::CString::StringVector m_materialCopies;       /**< the materials of the model that was shown, by material of the scene (empty: none found); CModelView holds them */
    CORE::CString::StringVector m_materialCopyGroups;   /**< the resource group of each */
    UInt32 m_surfaceWidth;
    UInt32 m_surfaceHeight;
    CORE::CString m_editJoint;                  /**< the joint of the edit or drag under way, empty for none */
    TBoneStartVector m_editStart;               /**< the bone of the edit first, then its children */
    MATH::TFloat32Matrix4D m_editBind;          /**< the bind transform of the joint in the scene at the start */
    GUCEF::set< CORE::CString > m_posed;        /**< the bones posed by hand */
    bool m_childrenFollow;
    bool m_gizmoBindColours;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CJOINTEDITTOOL_H ? */
