/*
 *  AssetWorkbenchStageOGRE: a model in the Ogre 1.x stage backend: the mesh, its entity, materials, level of detail and display modes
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreEntity.h>
#include <OgreMesh.h>

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#include "animpluginOGRE_COgreAnimatedEntity.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREANIMATEDENTITY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStagePreparedModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEPREPAREDMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H
#include "AssetWorkbenchStageOGRE_COgreSkinWeightDisplay.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESKINWEIGHTDISPLAY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H
#include "AssetWorkbenchStageOGRE_COgreStageDeformedSurface.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H
#include "AssetWorkbenchStageOGRE_COgreStageMorphWeights.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMORPHWEIGHTS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H
#include "AssetWorkbenchStageOGRE_COgreStageSocketAttachment.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESOCKETATTACHMENT_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine half of a model on Ogre 1.x: an Ogre .mesh, or a source model that the Assimp codec of Ogre reads (the resource name
 *  has the extension of the format), as an entity in the content node of a COgreWorkbenchStage. It loads and unloads the mesh with the
 *  materials its loader made, shows it in one of the display modes (the polygon mode of the stage, a checker or vertex colour
 *  material on every sub mesh, or the skin weight display of COgreSkinWeightDisplay in the place of the entity), forces a level of
 *  detail, and reads the facts of the mesh back (COgreMeshInspector).
 *
 *  The placement of the model (SetTransform()) is that of the content node of the stage: the overlays of the stage (bounds, normals,
 *  bones) are in the space of the mesh below that node, so they follow the model.
 *
 *  The skeleton and pose calls of CIStageModel work on the skeleton instance of the entity: the joints are the bones of the skeleton
 *  definition that GetSkeletonDefinition() imports from the skeleton of the mesh (by name), the pose is applied through
 *  ANIMPLUGINOGRE::COgreAnimatedEntity, and the joint transforms are the bone transforms of Ogre (the bind spaces are the initial
 *  state of the bones). The morph weights of CModelView and the sockets of the effects still work on the entity (GetEntity()).
 *
 *  Made by COgreWorkbenchStage::CreateModel() and owned by that stage; used on the thread of the renderer.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageModel : public ASSETWORKBENCH::CIStageModel
{
    public:

    explicit COgreStageModel( COgreWorkbenchStage& stage );

    virtual ~COgreStageModel() GUCEF_VIRTUAL_OVERRIDE;

    /** The Ogre object of a model of the line; NULL for another kind */
    static COgreStageModel* From( ASSETWORKBENCH::CIStageModel* model );

    /** Whether the Root of Ogre exists: what a model holds can be taken out of it only then */
    static bool IsEngineAvailable( void );

    virtual bool IsEngineUp( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A source model names the pictures its author had on the disk: what is not in the resource group is taken off the materials
     *  (named with their groups), which then show their own colours
     */
    static void RemoveMissingTextures( const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups, const CORE::CString& groupName );

    /**
     *  The colour factors of a glTF model are linear; the loader puts them in the materials as they are, with a white
     *  ambient reflectance. For a mesh of a .gltf or .glb file the diffuse colour of its materials (named with their
     *  groups) is made the gamma encoded factor, which both the shading in display space and the metal_roughness stage
     *  read it as, and a material without that stage gets it as its ambient colour too. A material is adjusted once; a
     *  mesh of another format is left alone
     */
    static void ApplySourceColourSpace( const CORE::CString& meshName, const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups );

    /*
     *  CIStageObject
     */

    /** Sets the orientation and the position of the content node of the stage; the scale is not used */
    virtual void SetTransform( const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    /** Places the node of the entity: orientation, position and a uniform scale; the content node is not touched */
    virtual void SetOwnTransform( const MATH::CTTransform3D< Float32 >& transform, Float32 scale ) GUCEF_VIRTUAL_OVERRIDE;

    /** Shows or hides the entity of the model (or the weight display that stands in for it) */
    virtual void SetVisible( bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    /** The box of the entity in the world; false while nothing is loaded */
    virtual bool GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  CIStageModel
     */

    virtual bool Load( const CORE::CString& group, const CORE::CString& name, ASSETWORKBENCH::CIStagePreparedModel* prepared, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /** Not made: Ogre 1.x shows a built model as a mesh of the resource system (Load()); answers false with the reason */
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

    virtual bool ReadBoneAssignments( UInt32 subMeshIndex, ASSETWORKBENCH::CStageBoneAssignments& assignments ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSubMeshCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSubMeshVisible( UInt32 index, bool visible ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetSubMeshMaterial( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetSubMeshMaterialGroup( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetSubMeshMaterial( UInt32 index, const CORE::CString& material, const CORE::CString& group ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetMaterialChoices( CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void RemoveMissingTextures( CORE::CString::StringVector& removed ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void ApplySourceColourSpace( void ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The weight colours attach the skin weight display (a model without skin weights answers false with the reason); the heat map
     *  or the dominant bone colours are chosen with SetDominantBoneColours()
     */
    virtual bool SetDisplayMode( ASSETWORKBENCH::EStageDisplayMode mode, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /** Not made: the weight display of Ogre 1.x computes its colours itself (GetWeightDisplay()); answers false with the reason */
    virtual bool SetWeightColours( const ASSETWORKBENCH::CStageVertexColours& colours, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetLodLevelCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetForcedLod( Int32 level ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetCurrentLod( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The skeleton of the mesh as a definition, imported once per loaded model; an empty pointer for a model without skeleton */
    virtual ANIMATION::TSkeletonDefinitionPtr GetSkeletonDefinition( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ImportClips( GUCEF::vector< ANIMATION::TAnimationClipPtr >& clips, CORE::CString::StringVector& names, CORE::CString& problem ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the bones of the skeleton under manual control; the pose of ApplyPose() is what the mesh shows */
    virtual bool BindPose( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void UnbindPose( bool resetJoints ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplyPose( const ANIMATION::CPose& pose ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetJointTransform( UInt32 joint, ASSETWORKBENCH::EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetJointTransform( UInt32 joint, ASSETWORKBENCH::EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsJointPosedByHand( UInt32 joint ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetJointPosedByHand( UInt32 joint, bool byHand ) GUCEF_VIRTUAL_OVERRIDE;

    /** Every joint goes back to its bind transform and to the control of the engine */
    virtual void ResetJoints( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void RefreshJoints( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The offsets of the bones of Ogre */
    virtual bool GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Not made: the sockets of the effects follow the bones through GetAnimatedEntity(); answers false */
    virtual bool AttachToJoint( const CORE::CString& joint, ASSETWORKBENCH::CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  The Ogre objects, for what is still driven on them directly: the morph weights and the sockets of the effects
     */

    Ogre::Entity* GetEntity( void ) const;

    const Ogre::MeshPtr& GetMesh( void ) const;

    Ogre::SceneNode* GetNode( void ) const;

    /** Whether the loaded mesh has a skeleton */
    virtual bool HasSkeleton( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The pose animations of the mesh (the morph target animations) by name and length in milliseconds */
    void GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const;

    /** The size of the box of the geometry as Ogre has it, with its padding removed (what GetGeometryBounds() gives) */
    const Ogre::AxisAlignedBox& GetOgreGeometryBounds( void ) const;

    /** The pose binding of the skeleton, for the sockets that follow the bones */
    ANIMPLUGINOGRE::COgreAnimatedEntity& GetAnimatedEntity( void );

    /** The weight display of a skinned model; stands in for the entity while it is attached */
    virtual COgreSkinWeightDisplay& GetWeightDisplay( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const COgreSkinWeightDisplay& GetWeightDisplay( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Puts the weight display in the place of the entity (it stays until the model goes); false with the reason for a model without skin weights */
    virtual bool EnsureWeightDisplay( CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the weight display away and shows the entity again */
    virtual void DetachWeightDisplay( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The weight colours show the colour of the strongest bone instead of the heat map */
    virtual void SetDominantBoneColours( bool dominant ) GUCEF_VIRTUAL_OVERRIDE;

    virtual COgreStageMorphWeights& GetMorphWeights( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual COgreStageDeformedSurface& GetDeformedSurface( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The deformed surface was made or taken away: the materials and what is visible are set again */
    void OnSurfaceChanged( void );

    virtual void ListResources( const CORE::CString& pattern, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OpenResource( const CORE::CString& name, CORE::CDynamicBuffer& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual COgreStageSocketAttachment& GetSocketAttachment( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreStageModel( const COgreStageModel& src );
    COgreStageModel& operator=( const COgreStageModel& src );

    /** The Ogre bone of a joint of the skeleton definition, NULL when the model has no such joint */
    Ogre::Bone* GetBone( UInt32 joint ) const;

    /** The joint of the skeleton definition of a bone handle of Ogre (the handle itself when the definition is not there) */
    UInt16 ToJoint( unsigned short handle ) const;

    /** Brings the derived transforms of the bones up to date without taking away the mark the entity skins moved bones by */
    void UpdateSkeleton( void ) const;

    void ApplyMaterials( void );
    void RemoveMissingTexturesOfModel( void );

    private:

    COgreWorkbenchStage& m_stage;
    Ogre::MeshPtr m_mesh;
    Ogre::Entity* m_entity;
    Ogre::SceneNode* m_node;
    CORE::CString m_meshName;
    CORE::CString m_groupName;
    ASSETWORKBENCH::SMeshStatistics m_statistics;
    ASSETWORKBENCH::EStageDisplayMode m_displayMode;
    bool m_dominantBoneColours;
    COgreSkinWeightDisplay m_weights;
    mutable ANIMATION::TSkeletonDefinitionPtr m_skeletonDefinition;
    mutable GUCEF::vector< UInt32 > m_handleToJoint;        /**< per bone handle of Ogre the joint of the definition */
    ANIMPLUGINOGRE::COgreAnimatedEntity m_animated;
    COgreStageMorphWeights m_morph;
    COgreStageDeformedSurface m_surface;
    COgreStageSocketAttachment m_sockets;
    Int32 m_forcedLod;
    CORE::CString::StringVector m_baseMaterials;
    CORE::CString::StringVector m_baseMaterialGroups;
    GUCEF::vector< bool > m_subMeshVisible;
    CORE::CString::StringVector m_ownedMaterials;
    bool m_meshIsManual;
    bool m_visible;
    Ogre::AxisAlignedBox m_geometryBounds;
    GUCEF::vector< Ogre::AxisAlignedBox > m_partBounds;
    CORE::CString::StringVector m_partNames;
    bool m_holdNext;
    Ogre::MeshPtr m_heldMesh;
    bool m_heldMeshIsManual;
    CORE::CString m_heldGroup;
    CORE::CString::StringVector m_heldMaterials;
    CORE::CString::StringVector m_heldTextures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */
