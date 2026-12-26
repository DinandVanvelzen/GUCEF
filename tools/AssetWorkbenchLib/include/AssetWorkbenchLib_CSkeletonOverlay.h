/*
 *  AssetWorkbenchLib: the joints and bones of a skeleton drawn over a model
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

#ifndef ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#define ASSETWORKBENCHLIB_CSKELETONOVERLAY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#include "gucefGEOMETRY_CTTriangleMesh.h"
#define GUCEF_GEOMETRY_CTTRIANGLEMESH_H
#endif /* GUCEF_GEOMETRY_CTTRIANGLEMESH_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#include "AssetWorkbenchLib_SStageLineVertex.h"
#define ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H
#endif /* ASSETWORKBENCHLIB_SSTAGELINEVERTEX_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#include "AssetWorkbenchLib_CStageDebugOverlayHolder.h"
#define ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H
#endif /* ASSETWORKBENCHLIB_CSTAGEDEBUGOVERLAYHOLDER_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#ifndef ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#include "AssetWorkbenchLib_CSceneTreeFileSystemAccess.h"
#define ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H
#endif /* ASSETWORKBENCHLIB_CSCENETREEFILESYSTEMACCESS_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws the skeleton of a model of the stage: a sphere per joint, a tapered (octahedral) shape from a joint to each child,
 *  a short stub at a leaf joint, the selected joints in orange with a ring, the joint under the pointer in yellow, and the names
 *  of joints as upright text that faces the camera, on a dark plate. It fills a GEOMETRY::CDebugDrawList and draws it with the
 *  debug overlay of the stage, in the content space of the stage: the points are in the space of the content node
 *  (the space of the mesh), so the overlay follows the up axis and the placement of the model.
 *
 *  - X-ray: on, the joints and bones are seen through the model (the parts behind it translucent) and can be picked there;
 *    off, the model hides them and a pick stops at the first triangle of the model. Names and the highlight of the selection
 *    are always drawn on top.
 *  - Size: the joint radius is clamp( 0.25 x median bone length, 0.004 x model radius, 0.02 x model radius ), times a scale
 *    of 0.25 to 4. A bone is as wide as 10% of its length, at most the joint radius.
 *  - Names: none, those of the selected joints (and the one under the pointer), or all; all is capped at MaxLabels labels and
 *    leaves out a label that would overlap one already placed (selected joints are placed first).
 *  - A joint without weighted vertices (a dead bone) is grey, when the mesh has bone weights at all.
 *  - The joints are named by their bones; the bone tree (GetJointTree()) has a folder per joint, holding the joint itself as
 *    the file "<name>.joint".
 *
 *  Use it on the thread of the renderer. The overlay is rebuilt when the skeleton, the selection, the camera or a setting
 *  changes; Refresh() reads the pose of the model again (a clip or a pose changed it).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSkeletonOverlay : public CORE::CObserver
{
    public:

    typedef MATH::CTPoint3D< Float32 > TPoint;
    typedef MATH::CTVector3D< Float32 > TVector;
    typedef GEOMETRY::CTRay3D< Float32 > TRay;

    enum ENamesMode
    {
        NAMES_NONE = 0      ,
        NAMES_SELECTED      ,
        NAMES_ALL           ,
        NAMES_COUNT
    };

    /** The layers of the draw list, drawn in this order */
    enum ELayer
    {
        LAYER_BONES = 1     ,
        LAYER_JOINTS        ,
        LAYER_HIGHLIGHT     ,
        LAYER_LABELS
    };

    enum { MaxLabels = 128 };

    static const Float32 MinimumSizeScale;      /**< 0.25 */
    static const Float32 MaximumSizeScale;      /**< 4 */
    static const UInt32 LabelPixelHeight;       /**< the letters of a name, in pixels of the view */

    class ASSETWORKBENCHLIB_PUBLIC_CPP SJoint
    {
        public:

        CORE::CString name;
        CORE::CString treePath;             /**< the folder of the joint in the bone tree */
        Int32 parent;                       /**< -1 for a root */
        UInt32 childCount;
        TPoint position;                    /**< as posed now, in the space of the content node */
        TPoint bindPosition;                /**< in the bind pose */
        TVector bindTranslation;            /**< local, relative to the parent */
        MATH::CTQuaternion< Float32 > bindRotation;
        TVector bindScale;
        UInt32 influencedVertices;          /**< with a weight above 0 */
        UInt32 dominatedVertices;           /**< with a weight above 0.5 */

        SJoint( void );
    };
    typedef GUCEF::vector< SJoint > TJointVector;

    explicit CSkeletonOverlay( CIWorkbenchStage& stage );

    virtual ~CSkeletonOverlay();

    /** Reads the skeleton of the model (false when it has none); the model radius sets the limits of the joint size. The model must outlive the attachment */
    bool Attach( CIStageModel& model, Float32 modelRadius );

    /** Lets go of the model and takes what was drawn out of the stage */
    void Detach( void );

    bool IsAttached( void ) const;

    /** The selection the overlay shows (and follows); NULL for none. Not owned */
    void SetSelection( CRigSelection* selection );
    CRigSelection* GetSelection( void ) const;

    void SetVisible( bool visible );
    bool IsVisible( void ) const;

    void SetXRay( bool xray );
    bool GetXRay( void ) const;

    void SetNamesMode( ENamesMode mode );
    ENamesMode GetNamesMode( void ) const;
    static const char* GetNamesModeName( ENamesMode mode );

    /** Scales the joints and bones, clamped to MinimumSizeScale .. MaximumSizeScale */
    void SetSizeScale( Float32 scale );
    Float32 GetSizeScale( void ) const;

    /** The radius a joint is drawn and picked with (the scale applied) */
    Float32 GetJointRadius( void ) const;

    /** The joint radius for a scale of 1: clamp( 0.25 x median bone length, 0.004 x model radius, 0.02 x model radius ) */
    static Float32 ComputeJointRadius( Float32 medianBoneLength, Float32 modelRadius );

    /** The joint under the pointer, drawn in yellow; -1 for none */
    void SetHoveredJoint( Int32 index );
    Int32 GetHoveredJoint( void ) const;

    /** The camera the names face and are sized for: as the controller has it, for a view of this many pixels high */
    void SetCamera( const COrbitController& controller, UInt32 viewHeightInPixels );

    /** Reads the pose of the model again and draws it */
    void Refresh( void );

    /** Reads the bind pose of the skeleton again (it was changed: a joint moved in its rest pose) and draws it; the vertex counts stay */
    void RefreshBind( void );

    UInt32 GetJointCount( void ) const;
    const SJoint& GetJoint( UInt32 index ) const;
    const TJointVector& GetJoints( void ) const;
    Int32 FindJoint( const CORE::CString& name ) const;

    /** The joint of a path of the bone tree: its folder or its file "<name>.joint"; -1 for another path */
    Int32 FindJointByTreePath( const CORE::CString& path ) const;

    /**
     *  The joint a ray (in the coordinates of the world) points at: the nearest hit of a joint sphere or of a bone (a capsule,
     *  which stands for the joint it starts at); a joint wins a tie with a bone. Without x-ray a hit behind the first triangle of
     *  the model does not count. -1 for none
     */
    Int32 PickJoint( const TRay& worldRay ) const;

    /** The tree of the joints for a content browser: a folder per joint, holding the file "<name>.joint" */
    CORE::TFileSystemAccessPtr GetJointTree( void ) const;

    /** The Joint page of the inspector for a joint: name, parent, children, length, vertices, origin, pose and bind transforms */
    void WriteJointInspectorData( UInt32 index, CORE::CDataNode& joint ) const;

    /** The editors of that page (all read only: the edits are those of the rig edit session) */
    static void GetJointInspectorDescriptors( const CORE::CString& pagePath, GUI::CPropertyInspectorForm::TDescriptorMap& descriptors );

    /** What was drawn last */
    const GEOMETRY::CDebugDrawList& GetDrawList( void ) const;

    /** The overlay of the stage the joints are drawn with; NULL until something was drawn */
    CIStageDebugOverlay* GetOverlay( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CSkeletonOverlay > TEventCallback;

    void OnSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ReadJoints( void );
    void ReadPose( void );
    void CountInfluences( void );
    void BuildTree( void );
    void Rebuild( void );
    void AddBone( const TPoint& head, const TPoint& tail, Float32 width, UInt32 colour, UInt8 flags );
    void AddLabels( UInt8 flags );
    bool AddLabel( UInt32 index, bool emphasised, bool declutter );
    bool ReadOccluders( void ) const;
    bool ToContentSpace( const TRay& worldRay, TRay& contentRay ) const;
    UInt32 GetJointColour( UInt32 index ) const;
    bool IsSelected( UInt32 index ) const;

    CSkeletonOverlay( const CSkeletonOverlay& src );
    CSkeletonOverlay& operator=( const CSkeletonOverlay& src );

    private:

    /** A label placed in the view: its box in pixels, to keep the next ones from overlapping it */
    class SLabelBox
    {
        public:

        Float32 left;
        Float32 top;
        Float32 right;
        Float32 bottom;
    
        SLabelBox( void ) : left( 0.0f ), top( 0.0f ), right( 0.0f ), bottom( 0.0f ) {}
    };
    typedef GUCEF::vector< SLabelBox > TLabelBoxVector;

    CIWorkbenchStage& m_stage;
    CIStageModel* m_model;
    CStageDebugOverlayHolder m_overlay;
    GEOMETRY::CDebugDrawList m_list;
    TJointVector m_joints;
    CSceneTreeFileSystemAccess* m_tree;
    CORE::TFileSystemAccessPtr m_treePtr;
    CRigSelection* m_selection;
    bool m_visible;
    bool m_xray;
    ENamesMode m_namesMode;
    Float32 m_sizeScale;
    Float32 m_baseRadius;
    Float32 m_modelRadius;
    Int32 m_hovered;
    bool m_hasWeights;

    bool m_hasCamera;
    TPoint m_eye;                       /**< the camera in the space of the content node */
    TVector m_forward;
    TVector m_right;
    TVector m_up;
    Float32 m_tanHalfFieldOfView;
    UInt32 m_viewHeight;

    TLabelBoxVector m_labelBoxes;
    TStageLineVertexVector m_textLines;

    mutable GEOMETRY::CTTriangleMesh< Float32 > m_occluders;
    mutable GEOMETRY::CTMeshBvh< Float32 > m_occluderBvh;
    mutable bool m_occludersRead;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSKELETONOVERLAY_H ? */
