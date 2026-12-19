/*
 *  AssetWorkbenchStageOGRENEXT: the model of a stage of the cook target "ogrenext"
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
#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextSkinWeightDisplay.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSKINWEIGHTDISPLAY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageDeformedSurface.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMorphWeights.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMORPHWEIGHTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageSocketAttachment.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGESOCKETATTACHMENT_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#include "animpluginOGRENEXT_COgreNextAnimatedItem.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTANIMATEDITEM_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "ogrestd/vector.h"
#include "OgreFastArray.h"
#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Item;
    class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextWorkbenchStage;

/**
 *  The model of a stage of the cook target "ogrenext": an Item on a v2 mesh in a scene node below the content node of the stage.
 *
 *  A v2 mesh file (the cooked output of the target) is loaded as it is; a v1 mesh file is loaded as a v1 mesh and imported with
 *  MeshManager::createByImportingV1. The materials of a v1 mesh are scripts of the RTSS line, which OgreNext has no counterpart of, so
 *  every sub mesh of an import gets the default datablock of the physically based HLMS explicitly, and the source description says so.
 *  A v2 mesh names a datablock per sub mesh; one that is not there is replaced by that default datablock the same way.
 *
 *  A sub mesh that is hidden shows a datablock that draws nothing (COgreNextWorkbenchDatablocks::EnsureHidden()), as an Item has no
 *  visibility of its sub items. The display modes "shaded" and "wireframe" are offered; the others answer with the reason. OgreNext
 *  chooses the level of detail of an item from the values of its mesh; SetForcedLod() gives the item values of its own that every
 *  view finds the same level with.
 *
 *  The skeleton of the mesh (a v1 skeleton that the v2 mesh names; its bone indices are the bone indices of the skeleton definition of
 *  the mesh) is imported into a skeleton definition of gucefANIMATION, and ANIMPLUGINOGRENEXT::COgreNextAnimatedItem drives the bones of
 *  the skeleton instance of the item with the poses ApplyPose() is given. The joints are those of that definition; the transforms of
 *  the joints in the two model spaces are computed from the local transforms of the bones, so they are current without a frame in
 *  between. The skeleton definition of a mesh is shared by every item of that mesh, so the rest pose that SetJointTransform() with a bind
 *  space gives a joint is kept here and stays until the model is unloaded: the joints read as that rest pose and as the pose on top
 *  of it, the bones of the item get what shows the mesh that way (ShowJoints()). The weight display (EnsureWeightDisplay()) stands in for the item: while it is
 *  attached the item is hidden and the display, which has a skeleton instance of its own, gets the bones of the item copied into it.
 *  The morph targets are the poses of the mesh (COgreNextStageMorphWeights).
 *
 *  A model built in memory (LoadBuilt()) is made by the cooker "ogrenext" of the converter. The model keeps what the cooker made and
 *  gives it back to the cooker when it lets go of the mesh, so the plugin of the cooker stays loaded as long as such a model is shown.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageModel : public ASSETWORKBENCH::CIStageModel
{
    public:

    explicit COgreNextStageModel( COgreNextWorkbenchStage& stage );

    virtual ~COgreNextStageModel() GUCEF_VIRTUAL_OVERRIDE;

    /** The item of the loaded model, NULL while none is loaded */
    Ogre::Item* GetItem( void ) const;

    /** The animated item of the pose binding; bound after a successful BindPose() */
    ANIMPLUGINOGRENEXT::COgreNextAnimatedItem& GetAnimatedItem( void );

    /** The v2 mesh of the loaded model; empty while none is loaded */
    const Ogre::MeshPtr& GetMesh( void ) const;

    /** The v1 mesh that the v2 mesh was imported from; empty for any other model */
    const Ogre::v1::MeshPtr& GetMeshV1( void ) const;

    /** The morph targets, rest weights and clips of a model built in memory, as the cooked documents describe them; NULL for any other model */
    const CORE::CDataNode* GetBuiltMorph( void ) const;

    /** The scene node of the model, below the content node of the stage; NULL while none is loaded */
    Ogre::SceneNode* GetNode( void ) const;

    /** Whether the loaded mesh is a v1 mesh that was imported into a v2 mesh */
    bool IsImportedFromV1( void ) const;

    /**
     *  The stage takes its scene manager away: the item and the datablocks of the model go first, the mesh stays loaded so that the
     *  model can show it in the next scene manager of the stage
     */
    void OnStageShutdown( void );

    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Load( const CORE::CString& group, const CORE::CString& name, ASSETWORKBENCH::CIStagePreparedModel* prepared, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Shows a mesh of the scene, built by the cooker of the line: the first skinned one, else the first one. 'options' are those of
     *  CIAssetCooker::BuildInMemory(). False with the reason when the cooker is not loaded or cannot build the scene
     */
    virtual bool LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Unload( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void HoldOnUnload( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseHeld( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasHeld( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsLoaded( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsMadeByApplication( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetSourceDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetStatistics( ASSETWORKBENCH::SMeshStatistics& statistics ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RefreshMaterialStatistics( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetGeometryBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                    CORE::CString::StringVector* partNames ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadSubMesh( UInt32 subMeshIndex, ASSETWORKBENCH::SSubMeshGeometry& geometry ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The joints of the assignments are those of the skeleton definition; false for a sub mesh without blend streams */
    virtual bool ReadBoneAssignments( UInt32 subMeshIndex, ASSETWORKBENCH::CStageBoneAssignments& assignments ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSubMeshCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSubMeshVisible( UInt32 index, bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The name the sub mesh has in the mesh, or the name last given with SetSubMeshMaterial() */
    virtual CORE::CString GetSubMeshMaterial( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The resource group of the mesh; empty for an index that is not a sub mesh */
    virtual CORE::CString GetSubMeshMaterialGroup( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Shows the datablock of that name on the sub mesh; false for a datablock that is not there */
    virtual bool SetSubMeshMaterial( UInt32 index, const CORE::CString& material, const CORE::CString& group ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMaterialChoices( CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RemoveMissingTextures( CORE::CString::StringVector& removed ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ApplySourceColourSpace( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetDisplayMode( ASSETWORKBENCH::EStageDisplayMode mode, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /** False with the reason: the weight colours are those the weight display computes from the skin weights itself */
    virtual bool SetWeightColours( const ASSETWORKBENCH::CStageVertexColours& colours, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetLodLevelCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Every view draws the level, the last one for a level that is not there; -1 lets OgreNext choose */
    virtual void SetForcedLod( Int32 level ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetCurrentLod( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual ANIMATION::TSkeletonDefinitionPtr GetSkeletonDefinition( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ImportClips( GUCEF::vector< ANIMATION::TAnimationClipPtr >& clips, CORE::CString::StringVector& names, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindPose( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void UnbindPose( bool resetJoints ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplyPose( const ANIMATION::CPose& pose ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetJointTransform( UInt32 joint, ASSETWORKBENCH::EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetJointTransform( UInt32 joint, ASSETWORKBENCH::EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsJointPosedByHand( UInt32 joint ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetJointPosedByHand( UInt32 joint, bool byHand ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ResetJoints( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RefreshJoints( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AttachToJoint( const CORE::CString& joint, ASSETWORKBENCH::CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetOwnTransform( const MATH::CTTransform3D< Float32 >& transform, Float32 scale ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsEngineUp( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasSkeleton( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COgreNextSkinWeightDisplay& GetWeightDisplay( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const COgreNextSkinWeightDisplay& GetWeightDisplay( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool EnsureWeightDisplay( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DetachWeightDisplay( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetDominantBoneColours( bool dominant ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageMorphWeights& GetMorphWeights( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual COgreNextStageDeformedSurface& GetDeformedSurface( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The deformed surface was made or taken away: the datablocks and what is visible are set again */
    void OnSurfaceChanged( void );

    virtual void ListResources( const CORE::CString& pattern, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OpenResource( const CORE::CString& name, CORE::CDynamicBuffer& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageSocketAttachment& GetSocketAttachment( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextStageModel( const COgreNextStageModel& src );
    COgreNextStageModel& operator=( const COgreNextStageModel& src );

    /** The bone of the skeleton instance of the item that a joint of the skeleton definition stands for; NULL for none */
    Ogre::Bone* GetBone( UInt32 joint ) const;

    /** The joint of the skeleton definition for a bone index of the skeleton definition of the mesh */
    UInt16 ToJoint( UInt32 boneIndex ) const;

    /** The v1 skeleton the mesh names, loaded; empty for a mesh without skeleton */
    Ogre::v1::SkeletonPtr FindV1Skeleton( void ) const;

    /** The local transform of a joint in the bind pose, or as it is shown now */
    bool ReadLocalTransform( UInt32 joint, bool posed, MATH::CTTransform3D< Float32 >& transform ) const;

    /** The local transform of the bone of a joint; false without a bone, 'transform' unchanged */
    bool ReadBone( UInt32 joint, MATH::CTTransform3D< Float32 >& transform ) const;

    /** Gives the bones what shows the joints 'm_shown' with the rest pose 'm_rest', when this model has a rest pose of its own */
    void ShowJoints( void );

    /** The transform of a joint relative to the model: the local transforms from the root of the skeleton down */
    bool ReadModelTransform( UInt32 joint, bool posed, MATH::CTTransform3D< Float32 >& transform ) const;

    /** Gives the skeleton instance of the weight display the bones of the item, while the display is attached */
    void CopyBonesToWeightDisplay( void );

    /** Takes the item, its node and the datablock copies out of the scene; the mesh stays */
    void DestroyItem( void );

    /** Lets go of the mesh (and the v1 mesh it was imported from) unless another model shows it; held ones wait for ReleaseHeld() */
    void ReleaseMesh( void );

    /** Gives what the cooker built in memory back to it; the mesh is not used any more */
    static void ReleaseBuilt( CORE::CDataNode& built );

    /** Gives every sub item the datablock it shows: that of its material, the hidden one, or the wireframe copy of its material */
    void ApplyMaterials( void );

    /** The datablock a sub mesh shows without hiding and wireframe: the one of its material name, or the default one of the physically based HLMS */
    Ogre::HlmsDatablock* ResolveDatablock( UInt32 index ) const;

    void DestroyWireframeCopies( void );

    private:

    COgreNextWorkbenchStage& m_stage;
    Ogre::MeshPtr m_mesh;
    Ogre::v1::MeshPtr m_meshV1;
    Ogre::Item* m_item;
    Ogre::SceneNode* m_node;
    CORE::CString m_meshName;
    CORE::CString m_groupName;
    ASSETWORKBENCH::SMeshStatistics m_statistics;
    ASSETWORKBENCH::EStageDisplayMode m_displayMode;
    GUCEF::vector< CORE::CString > m_baseMaterials;     /**< per sub mesh: the name of its datablock, as the mesh names it or as it was set */
    GUCEF::vector< bool > m_materialChosen;             /**< per sub mesh: the datablock was set with SetSubMeshMaterial() */
    GUCEF::vector< bool > m_subMeshVisible;
    CORE::CString::StringVector m_wireframeCopies;      /**< the names of the datablock copies of the wireframe display, per sub mesh while the mode is on */
    bool m_meshIsManual;
    bool m_meshIsBuilt;                     /**< the cooker made the mesh in memory, 'm_built' is its record of that */
    CORE::CDataNode m_built;
    CORE::CDataNode m_builtMorph;           /**< see GetBuiltMorph() */
    bool m_importedFromV1;
    bool m_visible;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > m_geometryBounds;
    bool m_hasGeometryBounds;
    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > > m_partBounds;
    CORE::CString::StringVector m_partNames;
    bool m_holdNext;
    Ogre::MeshPtr m_heldMesh;
    Ogre::v1::MeshPtr m_heldMeshV1;
    bool m_heldMeshIsManual;
    bool m_heldMeshIsBuilt;
    CORE::CDataNode m_heldBuilt;
    COgreNextSkinWeightDisplay m_weights;
    COgreNextStageMorphWeights m_morph;
    COgreNextStageDeformedSurface m_surface;
    COgreNextStageSocketAttachment m_sockets;
    ANIMPLUGINOGRENEXT::COgreNextAnimatedItem m_animated;
    mutable ANIMATION::TSkeletonDefinitionPtr m_skeletonDefinition;
    mutable GUCEF::vector< UInt32 > m_handleToJoint;    /**< per bone index of the skeleton definition of the mesh: the joint of the skeleton definition */
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > m_displayJoints;    /**< the skinning matrices per joint, kept to be reused */
    GUCEF::vector< MATH::CTMatrix4D< Float32 > > m_displayBones;     /**< the skinning matrices per bone index of the mesh, given to the weight display */
    Ogre::FastArray< Ogre::Real > m_forcedLod;      /**< the values that force a level of detail on the item; empty without a forced level */
    GUCEF::vector< MATH::CTTransform3D< Float32 > > m_rest;     /**< per joint: the local rest transform of this model; empty while that is the one of the definition */
    GUCEF::vector< MATH::CTTransform3D< Float32 > > m_shown;    /**< per joint: the local transform that is shown with 'm_rest'; empty with it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEMODEL_H ? */
