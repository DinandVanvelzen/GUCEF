/*
 *  AssetWorkbenchLib: the model view: an Ogre mesh in a stage with display modes, bounds, bones, animation, LOD and sub mesh controls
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

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#define ASSETWORKBENCHLIB_CMODELVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#include "gucefGUI_CPropertyInspectorForm.h"
#define GUCEF_GUI_CPROPERTYINSPECTORFORM_H
#endif /* GUCEF_GUI_CPROPERTYINSPECTORFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#include "AssetWorkbenchLib_COrbitController.h"
#define ASSETWORKBENCHLIB_CORBITCONTROLLER_H
#endif /* ASSETWORKBENCHLIB_CORBITCONTROLLER_H ? */

#ifndef GUCEF_MATH_CTQUATERNION_H
#include "gucefMATH_CTQuaternion.h"
#define GUCEF_MATH_CTQUATERNION_H
#endif /* GUCEF_MATH_CTQUATERNION_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#include "AssetWorkbenchLib_CSkeletonOverlay.h"
#define ASSETWORKBENCHLIB_CSKELETONOVERLAY_H
#endif /* ASSETWORKBENCHLIB_CSKELETONOVERLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#include "AssetWorkbenchLib_CModelRigFeatures.h"
#define ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#endif /* ASSETWORKBENCHLIB_CMODELRIGFEATURES_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELANIMATOR_H
#include "AssetWorkbenchLib_CModelAnimator.h"
#define ASSETWORKBENCHLIB_CMODELANIMATOR_H
#endif /* ASSETWORKBENCHLIB_CMODELANIMATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CIWorkbenchStage;
class CRigSelection;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One model in a stage: an Ogre .mesh or a source model that the Assimp codec of Ogre reads (the resource name has the
 *  extension of the format). The engine half of the model is a CIStageModel of the stage (loading, materials, display modes,
 *  level of detail, what the mesh holds); this class is what the workbench does with it. What it offers:
 *    - display modes: shaded, wireframe (the polygon mode of the camera), normals and tangents (the vectors drawn as lines over
 *      the shaded model), UV checker (a checkerboard material on every sub mesh), vertex colours (an unlit material that shows
 *      the colours of the vertices), and for a skinned model bone weights (a heat map of the selected joints) and dominant bone;
 *      the skin weights are shown by the skin weight display of the model, which stands in for it and can change them (weight painting);
 *    - the bounding box and the bones of the skeleton as lines;
 *    - the animation of the skeleton through gucefANIMATION (CModelAnimator): its own clips, procedural motion, graphs and
 *      retargeted clips, played by time (SetClipTime());
 *    - the weights of the morph targets (the poses of the mesh) through the morph weights of the model: the pose animations of a model
 *      without a skeleton are its clips, the scalar tracks of the clip of an asset play on a model with one, and the weights can
 *      be set by hand (SetMorphWeight());
 *    - the level of detail: automatic by distance, or one level forced, and the distance and level of this frame;
 *    - visibility and material of each sub mesh;
 *    - the statistics, and the inspector data and descriptors for the properties above;
 *    - the UV layout of a sub mesh as a picture.
 *  Not made: shading of the normals as colours, and the collider overlay.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CModelView
{
    public:

    enum EDisplayMode
    {
        DISPLAYMODE_SHADED = 0      ,
        DISPLAYMODE_WIREFRAME       ,
        DISPLAYMODE_NORMALS         ,
        DISPLAYMODE_TANGENTS        ,
        DISPLAYMODE_UV_CHECKER      ,
        DISPLAYMODE_VERTEX_COLOURS  ,
        DISPLAYMODE_BONE_WEIGHTS    ,   /**< a heat map of the weight of the selected joints (their sum), with a contour line every 0.1 */
        DISPLAYMODE_DOMINANT_BONE   ,   /**< every vertex in the colour of its strongest bone */
        DISPLAYMODE_COUNT
    };

    /** The axis of the file that points up. Automatic follows the convention of the format (see IsPrintFormat()) */
    enum EUpAxis
    {
        UPAXIS_AUTOMATIC = 0    ,
        UPAXIS_Y                ,
        UPAXIS_Z                ,
        UPAXIS_COUNT
    };

    /**
     *  Where the model stands. As authored keeps the coordinates of the file; on the grid puts the middle of the model on
     *  the origin and its lowest point on the ground. Automatic follows the convention of the format (see IsPrintFormat())
     */
    enum EPlacement
    {
        PLACEMENT_AUTOMATIC = 0     ,
        PLACEMENT_AS_AUTHORED       ,
        PLACEMENT_ON_GRID           ,
        PLACEMENT_COUNT
    };

    struct SClip
    {
        CORE::CString name;
        UInt32 lengthInMs;
    };
    typedef GUCEF::vector< SClip > TClipVector;

    /**
     *  The stage must outlive the view. The view makes its model with CIWorkbenchStage::CreateModel() and gives it back when it goes;
     *  the animation, the skeleton overlay and the morph weights are driven on that model (CIStageModel)
     */
    explicit CModelView( CIWorkbenchStage& stage );

    ~CModelView();

    /**
     *  Loads a mesh of a resource group and puts it in the stage; the mesh of a name that is loaded already is loaded again.
     *  A mesh without geometry (an importer that read nothing) is a failure
     */
    bool LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName );

    /**
     *  As LoadMesh() with the result of CIWorkbenchStageBackend::PrepareModel() (or NULL): the thread of the renderer then makes the
     *  engine objects only. What the preparation made is used up; the caller still gives the object back with DiscardPrepared()
     */
    bool LoadMesh( const CORE::CString& groupName, const CORE::CString& meshName, CIStagePreparedModel* prepared );

    /**
     *  Shows a model that the cooker of the stage builds in memory of a scene (CIStageModel::LoadBuilt()), which has one mesh
     *  (CSourceModelReader::Read()). 'meshName' is the name the view shows; false with the reason
     */
    bool LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& meshName, CORE::CString& problem );

    /** Takes the mesh and what was drawn for it out of the stage, and out of Ogre */
    void Unload( void );

    /**
     *  The next Unload() (also the one of a LoadMesh()) keeps the mesh that is shown, the materials its loader made and the textures
     *  they use in Ogre, until ReleaseHeld(): what is shown next can use them (the model of a rig edit session is built by the cooker
     *  and keeps the materials of the model that was shown). A mesh held before is let go of first
     */
    void HoldOnUnload( void );

    /** Lets go of what HoldOnUnload() kept, as Unload() would have */
    void ReleaseHeld( void );

    bool HasHeld( void ) const;

    bool IsLoaded( void ) const;

    /** The engine half of the model */
    CIStageModel& GetStageModel( void );
    const CIStageModel& GetStageModel( void ) const;

    /** Counts the models that were loaded: what an owner of a view of the model compares to know that it shows another one */
    UInt32 GetLoadSerial( void ) const;

    const SMeshStatistics& GetStatistics( void ) const;
    const CORE::CString& GetMeshName( void ) const;
    /** The resource group of Ogre the mesh was loaded from */
    const CORE::CString& GetGroupName( void ) const;

    /** The bounding sphere of the mesh as it stands in the stage, after the up axis and the placement: the center and the radius */
    void GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const;

    /** Points the controller at the mesh and sets the grid to a size that suits it */
    void FrameInController( COrbitController& controller );

    /*
     *  Display
     */

    void SetDisplayMode( EDisplayMode mode );
    EDisplayMode GetDisplayMode( void ) const;
    static const char* GetDisplayModeName( EDisplayMode mode );

    /** Whether a mode shows skin weights: bone weights or dominant bone */
    static bool IsWeightDisplayMode( EDisplayMode mode );

    /**
     *  Puts the skin weight display in the place of the entity of a skinned model (it stays until the model goes, so weights that
     *  were changed in it stay shown in every display mode); false with the reason for a model without skin weights
     */
    bool EnsureWeightDisplay( CORE::CString& problem );
    CIStageSkinWeightDisplay& GetWeightDisplay( void );
    const CIStageSkinWeightDisplay& GetWeightDisplay( void ) const;

    /** The joints the heat map shows instead of the selected ones (the bone that is painted); empty: the selected ones again */
    void SetHeatBones( const CORE::CString::StringVector& names );
    /** The joints the heat map shows */
    const CORE::CString::StringVector& GetHeatBones( void ) const;

    void SetBoundsVisible( bool visible );
    bool IsBoundsVisible( void ) const;

    void SetSkeletonVisible( bool visible );
    bool IsSkeletonVisible( void ) const;

    /** The joints and bones drawn over the model: x-ray, names, size, hover, picking and the bone tree */
    CSkeletonOverlay& GetSkeletonOverlay( void );
    const CSkeletonOverlay& GetSkeletonOverlay( void ) const;

    /** The selection of joints the skeleton shows and the inspector describes (its Joint page); not owned, NULL for none */
    void SetRigSelection( CRigSelection* selection );

    /*
     *  Orientation and placement: set on the content node of the stage, so the overlays (bounds, bones, normals) follow
     */

    void SetUpAxis( EUpAxis upAxis );
    EUpAxis GetUpAxis( void ) const;

    /** UPAXIS_Y or UPAXIS_Z: the setting, or for automatic the convention of the format of the loaded mesh */
    EUpAxis GetEffectiveUpAxis( void ) const;
    static const char* GetUpAxisName( EUpAxis upAxis );

    void SetPlacement( EPlacement placement );
    EPlacement GetPlacement( void ) const;

    /** PLACEMENT_AS_AUTHORED or PLACEMENT_ON_GRID: the setting, or for automatic the convention of the format of the loaded mesh */
    EPlacement GetEffectivePlacement( void ) const;
    static const char* GetPlacementName( EPlacement placement );

    /**
     *  Whether files of the extension (without the dot, in any case) are made for 3D printing: stl, 3mf and amf. Their Z axis
     *  points up and their coordinates are those of the build plate, so automatic turns them Z up and puts them on the grid
     */
    static bool IsPrintFormat( const CORE::CString& extension );

    /** Where a model of this file name comes from: an Ogre mesh file as it is, or a quick look through the Assimp codec (not converted) */
    static CORE::CString GetSourceDescription( const CORE::CString& meshName );

    /** The rotation and the offset from the coordinates of the mesh to those of the stage */
    const MATH::CTQuaternion< Float32 >& GetPresentationOrientation( void ) const;
    const MATH::CTVector3D< Float32 >& GetPresentationOffset( void ) const;

    /*
     *  Sub meshes
     */

    UInt32 GetSubMeshCount( void ) const;
    bool IsSubMeshVisible( UInt32 index ) const;
    void SetSubMeshVisible( UInt32 index, bool visible );
    CORE::CString GetSubMeshMaterial( UInt32 index ) const;

    /**
     *  Gives a sub mesh another material (the display mode can still override it); false when there is no such material. The group
     *  says where to look first, the group of the mesh and the groups of the other sub meshes follow
     */
    bool SetSubMeshMaterial( UInt32 index, const CORE::CString& materialName, const CORE::CString& groupName = CORE::CString::Empty );

    /** Counts the materials and textures of the statistics again from those the sub meshes have, after they were given others */
    void RefreshMaterialStatistics( void );

    /** The names of the materials of the resource group of the mesh, to pick from */
    void GetMaterialChoices( CORE::CString::StringVector& names ) const;

    /*
     *  Level of detail
     */

    UInt32 GetLodLevelCount( void ) const;

    /** -1 for automatic, else the level that is drawn whatever the distance */
    void SetForcedLod( Int32 level );
    Int32 GetForcedLod( void ) const;

    /** The level that was drawn at the last frame and the distance of the camera to the mesh at the last Update() */
    UInt32 GetCurrentLod( void ) const;
    Float32 GetCameraDistance( void ) const;

    /*
     *  Animation
     */

    /** The animations the time line lists: the sources of the animator, by name and length */
    const TClipVector& GetClips( void ) const;

    /** The clip that is shown (-1: none, the bind pose) */
    bool SelectClip( Int32 index );
    Int32 GetSelectedClip( void ) const;

    /**
     *  Puts the selected clip at a time in milliseconds. 'continuous': the time line plays on from the time before, so a graph
     *  runs on by the difference; otherwise the pose is evaluated at the time from the start
     */
    void SetClipTime( UInt32 timeInMs, bool continuous = false );

    /** What plays on the skeleton; attached while a model with a skeleton is loaded */
    CModelAnimator& GetAnimator( void );
    const CModelAnimator& GetAnimator( void ) const;

    /** Lists the animations of the animator again (after a mapping or a library clip changed them) */
    void RefreshClips( void );

    /*
     *  Morph targets
     */

    /** What drives the weights of the morph targets of the model; attached while a model with poses is loaded */
    const CIStageMorphWeights& GetMorphApplier( void ) const;

    /** Whether the model has morph targets (poses) that can be weighted */
    bool HasMorphWeights( void ) const;

    /** Whether the clips of the time line are the pose animations of the mesh (a model without a skeleton): there is no animator then */
    bool HasMorphClips( void ) const;

    /** Whether the selected clip sets the weights of the morph targets (a pose animation, or scalar tracks of an asset clip) */
    bool IsMorphClipActive( void ) const;

    /** The weight of a morph target as it is shown now */
    Float32 GetMorphWeight( UInt32 index ) const;

    /** Shows a morph target at a weight; false for an index the model does not have. A clip that plays sets the weights again at its next time */
    bool SetMorphWeight( UInt32 index, Float32 weight );

    /** The same by name, as the applier finds it (the part after the last '/' or '.' counts); false for a name the model does not have */
    bool SetMorphWeight( const CORE::CString& name, Float32 weight );

    /** Every weight back to 0: the rest shape */
    void ResetMorphWeights( void );

    /*
     *  Cloth, hair and rig logic
     */

    /** What the cooked documents beside the mesh give the model; they follow the clip that is shown */
    const CModelRigFeatures& GetRigFeatures( void ) const;

    /** Switches the cloth, the hair or the rig logic; the setting stays for the next model */
    void SetRigFeatureEnabled( CModelRigFeatures::EFeature feature, bool enabled );

    /** Sets a control of the rig logic and shows what it does; false for a name that is not a control */
    bool SetRigControl( const CORE::CString& name, Float32 value );

    /** All controls of the rig logic back to their start */
    void ResetRigControls( void );

    /** The joints of the model were moved from outside of this view (joint editing): the cloth and the hair follow */
    void OnJointsMoved( void );

    /*
     *  Frame
     */

    /** Brings what depends on the camera or the animation up to date: the distance, the bones. Called before the stage draws */
    void Update( const COrbitController& controller );

    /*
     *  Inspector
     */

    /** The tree for the property inspector: View, Statistics, Features, Bounds and Submeshes */
    void WriteInspectorData( CORE::CDataNode& root ) const;

    /** The editors of the editable values of that tree */
    void GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const;

    /** Applies an edit of the inspector (by its path); false for a path or value that is not for the view */
    bool ApplyProperty( const CORE::CString& path, const CORE::CString& value );

    /*
     *  UV layout
     */

    /** The edges of the triangles of a sub mesh in texture space as a picture of size x size pixels; false without texture coordinates */
    bool RenderUvLayout( UInt32 subMeshIndex, UInt32 size, IMAGE::TPixelMapPtr& pixels ) const;

    private:

    CModelView( const CModelView& src );
    CModelView& operator=( const CModelView& src );

    /** The heat map shows the joints it is to show, and its changes are in the buffers */
    void UpdateWeightDisplay( void );
    void RebuildVectorLines( void );
    void RebuildBoundsLines( void );
    void RebuildSkeletonLines( void );
    void CollectClips( void );
    void CollectMorphClips( void );
    void ShowClipMorphWeights( UInt32 timeInMs );
    void ShowMorphWeights( void );

    /** The pose of the clip (or the rest pose) as it is without the rig logic, put on the model again */
    void ShowPlainPose( void );

    /** Brings the cloth, the hair and the rig logic to the pose that is shown, 'seconds' after the one before */
    void UpdateRigFeatures( Float32 seconds, bool jump );
    void ClearLines( void );
    void ApplyPresentation( void );
    bool IsPrintFormatMesh( void ) const;
    void ReadGeometry( void );
    /** Takes over the model that the stage loaded: its statistics, geometry, clips and skeleton */
    void OnModelLoaded( const CORE::CString& groupName, const CORE::CString& meshName );

    private:

    CIWorkbenchStage& m_stage;
    CIStageModel* m_model;
    UInt32 m_loadSerial;                            /**< the number of models loaded */
    CORE::CString m_meshName;
    CORE::CString m_groupName;
    SMeshStatistics m_statistics;
    EDisplayMode m_displayMode;
    bool m_boundsVisible;
    bool m_skeletonVisible;
    CSkeletonOverlay m_skeleton;
    CRigSelection* m_rigSelection;                  /**< not owned */
    CORE::CString::StringVector m_heatBones;        /**< shown instead of the selection when not empty */
    Int32 m_forcedLod;
    Float32 m_cameraDistance;
    Int32 m_selectedClip;
    TClipVector m_clips;
    CModelAnimator m_animator;
    CModelRigFeatures m_rigFeatures;
    CORE::CString m_rigControl;                     /**< the control of the rig logic that the inspector shows */
    ANIMATION::CPose m_rigPose;                     /**< the pose the rig logic starts from */
    CORE::CString::StringVector m_rigNames;         /**< the scalar tracks of the clip */
    GUCEF::vector< Float32 > m_rigValues;
    UInt32 m_clipTimeInMs;
    bool m_morphClips;                              /**< the clips are the pose animations of the mesh */
    bool m_morphDriven;                             /**< the weights shown are those of the selected clip */
    CORE::CString::StringVector m_morphNames;       /**< scratch for the weights of the scalar tracks of a clip */
    GUCEF::vector< Float32 > m_morphValues;
    GUCEF::vector< bool > m_subMeshVisible;
    bool m_meshIsManual;
    EUpAxis m_upAxis;
    EPlacement m_placement;
    MATH::CTQuaternion< Float32 > m_presentationOrientation;
    MATH::CTVector3D< Float32 > m_presentationOffset;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > m_geometryBounds;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > m_framingBounds;   /**< what the camera frames: the bounds without the sky and other giant background (see CSceneView::GetFramingBox()) */
    Float32 m_reach;                                /**< how far the farthest geometry is from the middle of the framing bounds */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */
