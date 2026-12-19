/*
 *  AssetWorkbenchLib: the engine half of a model shown in a stage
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

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#include "AssetWorkbenchLib_CIStageObject.h"
#define ASSETWORKBENCHLIB_CISTAGEOBJECT_H
#endif /* ASSETWORKBENCHLIB_CISTAGEOBJECT_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#define ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#define ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H
#endif /* ASSETWORKBENCHLIB_SSUBMESHGEOMETRY_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#define ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEBONEASSIGNMENTS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#include "AssetWorkbenchLib_CIStageDeformedSurface.h"
#define ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H
#include "AssetWorkbenchLib_CStageVertexColours.h"
#define ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVERTEXCOLOURS_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#include "AssetWorkbenchLib_EStageDisplayMode.h"
#define ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEDISPLAYMODE_H ? */

#ifndef ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H
#include "AssetWorkbenchLib_EStageJointSpace.h"
#define ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H
#endif /* ASSETWORKBENCHLIB_ESTAGEJOINTSPACE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_CTTRANSFORM3D_H
#include "gucefMATH_CTTransform3D.h"
#define GUCEF_MATH_CTTRANSFORM3D_H
#endif /* GUCEF_MATH_CTTRANSFORM3D_H ? */

#ifndef GUCEF_MATH_CTMATRIX4D_H
#include "gucefMATH_CTMatrix4D.h"
#define GUCEF_MATH_CTMATRIX4D_H
#endif /* GUCEF_MATH_CTMATRIX4D_H ? */

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchLib_CIStageSkinWeightDisplay.h"
#define ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHLIB_CISTAGESKINWEIGHTDISPLAY_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#include "AssetWorkbenchLib_CIStageMorphWeights.h"
#define ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMORPHWEIGHTS_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#include "AssetWorkbenchLib_CIStageSocketAttachment.h"
#define ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H
#endif /* ASSETWORKBENCHLIB_CISTAGESOCKETATTACHMENT_H ? */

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
namespace ASSETCONVERTER {
class CAssetScene;
}
namespace ANIMATION {
class CPose;
}

namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine half of a model in a stage (the engine half of CModelView, CMeshInspector, the skin weight display and the engine half of
 *  CModelAnimator): loading, the facts of the mesh, the sub meshes and their materials, the display modes, the level of detail, and
 *  the skeleton with its pose. Made by CIWorkbenchStage::CreateModel() and given back with DestroyObject().
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageModel : public CIStageObject
{
    public:

    virtual ~CIStageModel();

    /*
     *  Loading
     */

    /** Shows the model of a resource group; 'prepared' is what PrepareModel() made, or NULL to load without the preparation */
    virtual bool Load( const CORE::CString& group, const CORE::CString& name, CIStagePreparedModel* prepared, CORE::CString& problem ) = 0;

    /** Shows a model built in memory by the cooker of the target (CIAssetCooker::BuildInMemory()) */
    virtual bool LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CString& problem ) = 0;

    virtual void Unload( void ) = 0;

    /** The next Unload() keeps what was loaded until ReleaseHeld(), so that what the shown model uses stays valid meanwhile */
    virtual void HoldOnUnload( void ) = 0;

    virtual void ReleaseHeld( void ) = 0;

    virtual bool HasHeld( void ) const = 0;

    virtual bool IsLoaded( void ) const = 0;

    /** Whether the loaded model was made by the application (a prefab, a converted manual object) and not read from a file */
    virtual bool IsMadeByApplication( void ) const = 0;

    /** Where the model came from: "quick look: ... Assimp codec ..." or "built in memory by assetcookerOGRENEXT" */
    virtual CORE::CString GetSourceDescription( void ) const = 0;

    /** The names of the files of the resource group of the model that match a pattern with '*'; none for a model that was not loaded from a group */
    virtual void ListResources( const CORE::CString& pattern, CORE::CString::StringVector& names ) const = 0;

    /** The bytes of a file of the resource group of the model; false when there is none of that name */
    virtual bool OpenResource( const CORE::CString& name, CORE::CDynamicBuffer& content ) const = 0;

    /*
     *  Facts
     */

    /** The counts and features as the inspector lists them; the sub mesh counts are read from the model as it is now */
    virtual void GetStatistics( SMeshStatistics& statistics ) const = 0;

    /** Counts the materials and textures of the statistics again from those the sub meshes have, after they were given others */
    virtual void RefreshMaterialStatistics( void ) = 0;

    /** The bounds of the vertex positions of all sub meshes, without padding; false without positions */
    virtual bool GetGeometryBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                    CORE::CString::StringVector* partNames ) const = 0;

    virtual bool ReadSubMesh( UInt32 subMeshIndex, SSubMeshGeometry& geometry ) const = 0;

    virtual bool ReadBoneAssignments( UInt32 subMeshIndex, CStageBoneAssignments& assignments ) const = 0;

    /*
     *  Sub meshes and materials
     */

    virtual UInt32 GetSubMeshCount( void ) const = 0;

    virtual void SetSubMeshVisible( UInt32 index, bool visible ) = 0;

    virtual CORE::CString GetSubMeshMaterial( UInt32 index ) const = 0;

    /** The resource group of the material of a sub mesh; empty for an index that is not a sub mesh */
    virtual CORE::CString GetSubMeshMaterialGroup( UInt32 index ) const = 0;

    virtual bool SetSubMeshMaterial( UInt32 index, const CORE::CString& material, const CORE::CString& group ) = 0;

    virtual void GetMaterialChoices( CORE::CString::StringVector& names ) const = 0;

    virtual void RemoveMissingTextures( CORE::CString::StringVector& removed ) = 0;

    virtual void ApplySourceColourSpace( void ) = 0;

    /*
     *  Display
     */

    /** shaded, wireframe, uv checker, vertex colours or weight colours; false with the reason when the model cannot be shown so */
    virtual bool SetDisplayMode( EStageDisplayMode mode, CORE::CString& problem ) = 0;

    virtual bool SetWeightColours( const CStageVertexColours& colours, CORE::CString& problem ) = 0;

    /*
     *  Level of detail
     */

    virtual UInt32 GetLodLevelCount( void ) const = 0;

    /** -1 is automatic */
    virtual void SetForcedLod( Int32 level ) = 0;

    virtual UInt32 GetCurrentLod( void ) const = 0;

    /*
     *  Skeleton and pose
     */

    virtual ANIMATION::TSkeletonDefinitionPtr GetSkeletonDefinition( void ) const = 0;

    /**
     *  Appends every animation the model carries as a clip of its skeleton definition, with the name of the animation in 'names' at the
     *  same index; false with the reason when the model has no skeleton or an animation cannot be converted
     */
    virtual bool ImportClips( GUCEF::vector< ANIMATION::TAnimationClipPtr >& clips, CORE::CString::StringVector& names, CORE::CString& problem ) const = 0;

    /** From here on the engine animates nothing of its own: the pose of ApplyPose() is what is shown */
    virtual bool BindPose( CORE::CString& problem ) = 0;

    virtual void UnbindPose( bool resetJoints ) = 0;

    /** Allocates nothing once the pose is bound */
    virtual bool ApplyPose( const ANIMATION::CPose& pose ) = 0;

    /** The joints are those of the skeleton definition (GetSkeletonDefinition()); the model space is that of the model, below the content node of the stage */
    virtual bool GetJointTransform( UInt32 joint, EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const = 0;

    /**
     *  A preview edit of a joint. A joint set in a posed space keeps the scale it had when the transform is given in a model space; a joint
     *  set in a bind space is the new rest pose: the skeleton as it is now becomes the binding pose, so that the mesh stays where it is.
     *  The joint is not handed to the hand control by this (SetJointPosedByHand()).
     */
    virtual bool SetJointTransform( UInt32 joint, EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform ) = 0;

    /** Whether the transform of the joint is set by hand and not by the engine */
    virtual bool IsJointPosedByHand( UInt32 joint ) const = 0;

    /** Takes the joint under the control of the hand (its transform stays as set and the mesh follows it) or gives it back to the engine */
    virtual void SetJointPosedByHand( UInt32 joint, bool byHand ) = 0;

    virtual void ResetJoints( void ) = 0;

    /** Brings the joint transforms up to date with what the engine animates itself, before they are read for a whole skeleton */
    virtual void RefreshJoints( void ) = 0;

    /** Per joint of the skeleton definition the matrix that takes a vertex of the bind pose to its place in the pose now, in model space */
    virtual bool GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const = 0;

    virtual bool AttachToJoint( const CORE::CString& joint, CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset ) = 0;

    /**
     *  Places this model alone: its own node below the content node gets the orientation and position of the transform and a
     *  uniform scale. The content node and the other models are not touched, so several models can stand side by side
     */
    virtual void SetOwnTransform( const MATH::CTTransform3D< Float32 >& transform, Float32 scale ) = 0;

    /*
     *  Engine state
     */

    /** Whether the engine exists: what a model holds can be taken out of it only then */
    virtual bool IsEngineUp( void ) const = 0;

    /** Whether the loaded model has a skeleton */
    virtual bool HasSkeleton( void ) const = 0;

    /*
     *  Skin weights, morph targets and sockets
     */

    /** The weight display of a skinned model; it stands in for the model while it is attached */
    virtual CIStageSkinWeightDisplay& GetWeightDisplay( void ) = 0;
    virtual const CIStageSkinWeightDisplay& GetWeightDisplay( void ) const = 0;

    /** Puts the weight display in the place of the model (it stays until the model goes); false with the reason for a model without skin weights */
    virtual bool EnsureWeightDisplay( CORE::CString& problem ) = 0;

    /** Takes the weight display away and shows the model again */
    virtual void DetachWeightDisplay( void ) = 0;

    /** The weight colours show the colour of the strongest bone instead of the heat map */
    virtual void SetDominantBoneColours( bool dominant ) = 0;

    virtual CIStageMorphWeights& GetMorphWeights( void ) = 0;

    /** A copy of sub meshes with vertices that are given: what a simulated cloth is shown with */
    virtual CIStageDeformedSurface& GetDeformedSurface( void ) = 0;

    virtual CIStageSocketAttachment& GetSocketAttachment( void ) = 0;

    protected:

    CIStageModel( void );

    private:

    CIStageModel( const CIStageModel& src );
    CIStageModel& operator=( const CIStageModel& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */
