/*
 *  AssetConverterLib: an asset in the engine-neutral intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#define ASSETCONVERTERLIB_CASSETSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CCOORDINATESYSTEM_H
#include "gucefMATH_CCoordinateSystem.h"
#define GUCEF_MATH_CCOORDINATESYSTEM_H
#endif /* GUCEF_MATH_CCOORDINATESYSTEM_H ? */

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPROVENANCE_H
#include "AssetConverterLib_CAssetProvenance.h"
#define ASSETCONVERTERLIB_CASSETPROVENANCE_H
#endif /* ASSETCONVERTERLIB_CASSETPROVENANCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETNODE_H
#include "AssetConverterLib_CAssetNode.h"
#define ASSETCONVERTERLIB_CASSETNODE_H
#endif /* ASSETCONVERTERLIB_CASSETNODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKIN_H
#include "AssetConverterLib_CAssetSkin.h"
#define ASSETCONVERTERLIB_CASSETSKIN_H
#endif /* ASSETCONVERTERLIB_CASSETSKIN_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATION_H
#include "AssetConverterLib_CAssetAnimation.h"
#define ASSETCONVERTERLIB_CASSETANIMATION_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#include "AssetConverterLib_CAssetAnimationGraph.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKET_H
#include "AssetConverterLib_CAssetSocket.h"
#define ASSETCONVERTERLIB_CASSETSOCKET_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIAL_H
#include "AssetConverterLib_CAssetMaterial.h"
#define ASSETCONVERTERLIB_CASSETMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHT_H
#include "AssetConverterLib_CAssetLight.h"
#define ASSETCONVERTERLIB_CASSETLIGHT_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCAMERA_H
#include "AssetConverterLib_CAssetCamera.h"
#define ASSETCONVERTERLIB_CASSETCAMERA_H
#endif /* ASSETCONVERTERLIB_CASSETCAMERA_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSEQUENCE_H
#include "AssetConverterLib_CAssetSequence.h"
#define ASSETCONVERTERLIB_CASSETSEQUENCE_H
#endif /* ASSETCONVERTERLIB_CASSETSEQUENCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPREFAB_H
#include "AssetConverterLib_CAssetPrefab.h"
#define ASSETCONVERTERLIB_CASSETPREFAB_H
#endif /* ASSETCONVERTERLIB_CASSETPREFAB_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGASSIMULATION_H
#include "AssetConverterLib_CAssetGasSimulation.h"
#define ASSETCONVERTERLIB_CASSETGASSIMULATION_H
#endif /* ASSETCONVERTERLIB_CASSETGASSIMULATION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#include "AssetConverterLib_CAssetParticleSystem.h"
#define ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H
#endif /* ASSETCONVERTERLIB_CASSETPARTICLESYSTEM_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTERRAIN_H
#include "AssetConverterLib_CAssetTerrain.h"
#define ASSETCONVERTERLIB_CASSETTERRAIN_H
#endif /* ASSETCONVERTERLIB_CASSETTERRAIN_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGRASSTYPE_H
#include "AssetConverterLib_CAssetGrassType.h"
#define ASSETCONVERTERLIB_CASSETGRASSTYPE_H
#endif /* ASSETCONVERTERLIB_CASSETGRASSTYPE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H
#include "AssetConverterLib_CAssetInstanceBatch.h"
#define ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H
#endif /* ASSETCONVERTERLIB_CASSETINSTANCEBATCH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#include "AssetConverterLib_CAssetEnvironment.h"
#define ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#endif /* ASSETCONVERTERLIB_CASSETENVIRONMENT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETHIDDENFACESET_H
#include "AssetConverterLib_CAssetHiddenFaceSet.h"
#define ASSETCONVERTERLIB_CASSETHIDDENFACESET_H
#endif /* ASSETCONVERTERLIB_CASSETHIDDENFACESET_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#include "AssetConverterLib_CAssetSoundEmitter.h"
#define ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDECAL_H
#include "AssetConverterLib_CAssetDecal.h"
#define ASSETCONVERTERLIB_CASSETDECAL_H
#endif /* ASSETCONVERTERLIB_CASSETDECAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#include "AssetConverterLib_CAssetPhysicalMaterial.h"
#define ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H
#endif /* ASSETCONVERTERLIB_CASSETPHYSICALMATERIAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H
#include "AssetConverterLib_CAssetSubsurfaceProfile.h"
#define ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETSUBSURFACEPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#include "AssetConverterLib_CAssetLightProfile.h"
#define ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H
#include "AssetConverterLib_CAssetParameterCollection.h"
#define ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H
#endif /* ASSETCONVERTERLIB_CASSETPARAMETERCOLLECTION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCURVE_H
#include "AssetConverterLib_CAssetCurve.h"
#define ASSETCONVERTERLIB_CASSETCURVE_H
#endif /* ASSETCONVERTERLIB_CASSETCURVE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLOOKVOLUME_H
#include "AssetConverterLib_CAssetLookVolume.h"
#define ASSETCONVERTERLIB_CASSETLOOKVOLUME_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKVOLUME_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H
#include "AssetConverterLib_CAssetRuntimeVirtualTextureVolume.h"
#define ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H
#endif /* ASSETCONVERTERLIB_CASSETRUNTIMEVIRTUALTEXTUREVOLUME_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLOTH_H
#include "AssetConverterLib_CAssetCloth.h"
#define ASSETCONVERTERLIB_CASSETCLOTH_H
#endif /* ASSETCONVERTERLIB_CASSETCLOTH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETGROOM_H
#include "AssetConverterLib_CAssetGroom.h"
#define ASSETCONVERTERLIB_CASSETGROOM_H
#endif /* ASSETCONVERTERLIB_CASSETGROOM_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#include "AssetConverterLib_CAssetRigLogic.h"
#define ASSETCONVERTERLIB_CASSETRIGLOGIC_H
#endif /* ASSETCONVERTERLIB_CASSETRIGLOGIC_H ? */

#ifndef ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H
#include "AssetConverterLib_CAssetBakedLighting.h"
#define ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H
#endif /* ASSETCONVERTERLIB_CASSETBAKEDLIGHTING_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H
#include "AssetConverterLib_CSurfaceTransferSource.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSOURCE_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One asset in the engine-neutral model: what an importer reads from a source, what the normalisation and the
 *  post-processors work on and what an exporter writes as the intermediate (glTF plus the sidecar).
 *
 *  Everything refers to everything else by index into the lists here. The importer states the conventions of the
 *  source: the coordinate system (axes and units) and the normal map convention; the normalisation (CAssetNormaliser)
 *  brings them to those of glTF and records what it did in 'normalisation'. 'settings' are the effective settings of
 *  the asset (importer defaults, pack rules, presets and the per-asset override) which the pipeline sets before the
 *  import; 'dependencies' are the VFS paths of the files the import read besides the source (textures, .meta files,
 *  referenced materials, nested prefabs), which the importer adds and which become part of the cache key; 'references' are
 *  the relations the import resolved, with their kinds, which the sidecar writes as the normalized relations of the asset.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetScene
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::set< UInt32 > TUInt32Set;
    typedef GUCEF::vector< CAssetNode > TNodeVector;
    typedef GUCEF::vector< CAssetMesh > TMeshVector;
    typedef GUCEF::vector< CAssetSkin > TSkinVector;
    typedef GUCEF::vector< CAssetAnimation > TAnimationVector;
    typedef GUCEF::vector< CAssetMaterial > TMaterialVector;
    typedef GUCEF::vector< CAssetTexture > TTextureVector;
    typedef GUCEF::vector< CAssetLight > TLightVector;
    typedef GUCEF::vector< CAssetCamera > TCameraVector;
    typedef GUCEF::vector< CAssetLodGroup > TLodGroupVector;
    typedef GUCEF::vector< CAssetPrefab > TPrefabVector;
    typedef GUCEF::vector< CAssetParticleSystem > TParticleSystemVector;

    CORE::CString m_name;
    CAssetProvenance m_provenance;
    MATH::CCoordinateSystem m_coordinateSystem;       /**< of the source until the normalisation, then GUCEF's (glTF's) */
    TNormalMapConvention m_normalMapConvention;
    TNodeVector m_nodes;
    TUInt32Vector m_rootNodes;
    TMeshVector m_meshes;
    TSkinVector m_skins;
    TAnimationVector m_animations;
    TMaterialVector m_materials;
    TTextureVector m_textures;
    TLightVector m_lights;
    TCameraVector m_cameras;                          /**< attached to nodes by CAssetNode::camera */
    CAssetSequence::TSequenceVector m_sequences;      /**< timelines of property tracks, camera cuts, events, audio and clips; their transform channels are in the animation they name; the sidecar carries them ("sequences") */
    TLodGroupVector m_lodGroups;
    TPrefabVector m_prefabs;
    TParticleSystemVector m_particleSystems;     /**< attached to nodes by CAssetNode::particleSystem */
    CAssetGasSimulation::TGasSimulationVector m_gasSimulations;   /**< attached to nodes by CAssetNode::gasSimulation; their sources name particle systems of this scene */
    CAssetTerrain::TTerrainVector m_terrains;         /**< attached to nodes by CAssetNode::terrain; the layer materials are materials of this scene */
    CAssetSocket::TSocketVector m_sockets;            /**< attachment points below nodes (bones); the animation exporter writes those of a skeleton as a socket set */
    CAssetAnimationGraph::TAnimationGraphVector m_animationGraphs;   /**< blend spaces, state machines and controllers as graphs; the graph exporter writes them */
    CAssetAudioEffect::TAudioEffectVector m_audioEffects;        /**< the sounds of the asset */
    CAssetSoundEmitter::TSoundEmitterVector m_soundEmitters;     /**< where and when the effect plays its audio effects */
    CAssetFoliageType::TFoliageTypeVector m_foliageTypes;     /**< placement rules for one mesh each; CAssetInstanceBatch::foliageType indexes them */
    CAssetGrassType::TGrassTypeVector m_grassTypes;           /**< named lists of placement rules that terrain layers scatter */
    CAssetInstanceBatch::TInstanceBatchVector m_instanceBatches;   /**< many copies of one mesh asset as a transform list below a node */
    CAssetEnvironment m_environment;                  /**< ambient, background, fog, sun and sky; the sidecar carries it when it is not empty */
    CAssetHiddenFaceSet::THiddenFaceSetVector m_hiddenFaceSets;  /**< the outfits whose faces of a body CAssetSubMesh::hiddenBy names, at most 32 */
    CAssetDataObject::TDataObjectVector m_dataObjects;            /**< data a game reads (enumerations, structure types, data assets, controls, behaviour trees, ...); the sidecar carries them ("dataObjects") */
    CAssetDecal::TDecalVector m_decals;                           /**< projected decals; CAssetNode::decal indexes them, their materials are materials of this scene */
    CAssetPhysicalMaterial::TPhysicalMaterialVector m_physicalMaterials;  /**< contact properties; CAssetCollider::physicalMaterial indexes them; the glTF root extension KHR_physics_rigid_bodies and the sidecar ("physicalMaterials") carry them */
    GUCEF::vector< CAssetSubsurfaceProfile > m_subsurfaceProfiles;    /**< referenced by the "subsurfaceProfile" of the material extension GUCEF_materials_shading; the sidecar carries them */
    GUCEF::vector< CAssetLightProfile > m_lightProfiles;              /**< IES candela distributions; CAssetLight::lightProfile indexes them */
    GUCEF::vector< CAssetParameterCollection > m_parameterCollections;    /**< named scalar and vector values that the graphs of materials read as collections */
    GUCEF::vector< CAssetCurve > m_curves;                            /**< curves (value, vector and colour curves) that the data of the asset refers to by index */
    GUCEF::vector< CAssetMaterialGraph > m_materialGraphs;            /**< material graphs by hash; the extension GUCEF_material_graph of a material names one; the graph exporter writes them */
    CAssetLookVolume::TLookVolumeVector m_lookVolumes;            /**< volumes that override the look (exposure, tonemapping, grading) of the environment inside their bounds */
    CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector m_runtimeVirtualTextureVolumes;   /**< boxes that a runtime virtual texture covers (world height of a terrain, surface); the sidecar carries them ("runtimeVirtualTextureVolumes") */
    CAssetRigDocument::TRigDocumentVector m_rigDocuments;         /**< IK rigs, retargeters and rig programs that gucefANIMATION executes; the rig document exporter writes them */
    CAssetCloth::TClothVector m_cloths;                           /**< cloth simulations of garment meshes; CAssetCloth::mesh and ::skin index meshes and skins of this scene, ::colliderNodes nodes */
    CAssetGroom::TGroomVector m_grooms;                           /**< hair: strands, levels of detail (cards and helmet meshes are meshes of this scene) and the binding to a skin */
    CAssetRigLogic::TRigLogicVector m_rigLogics;                  /**< facial rig behaviour (controls, pose space deformers, joint and blend shape outputs) of a skin */
    CAssetBakedLighting m_bakedLighting;                          /**< lightmap pages, the bindings of nodes and instance batches to them, light probe fields and reflection probes; the sidecar carries it when it is not empty */
    CORE::CString::StringVector m_dependencies;
    CAssetReference::TReferenceVector m_references;    /**< the relations the import resolved, targets as VFS paths */
    CORE::CDataNode m_settings;
    CORE::CDataNode m_extras;
    CORE::CDataNode m_normalisation;
    CSurfaceTransferSource m_surfaceTransferSource;   /**< the meshes before their reduction, for a later step that takes their surface over; neither the sidecar nor the exporters write them */
    CORE::CDataNode m_rig;                            /**< the facts of the rig that only the sidecar carries ("rig"): the roles of bones and the outcome of rig edits (CRigEditPostProcessor); not exported */

    CAssetScene( void );

    /** Adds a node under the parent (a root node for -1); its index */
    UInt32 AddNode( const CORE::CString& nodeName, Int32 parentNode = -1 );

    /** The index of the first node with the name, -1 when there is none */
    Int32 FindNode( const CORE::CString& nodeName ) const;

    /** The transform of the node relative to the scene: the transforms of its parents and its own */
    MATH::TFloat32Matrix4D GetWorldMatrix( UInt32 node ) const;

    /** Adds a dependency of the import (a VFS path), once */
    void AddDependency( const CORE::CString& vfsPath );

    /**
     *  Records a resolved relation of the asset to the file 'vfsPath', once. 'via' is the reference as the
     *  source wrote it. It does not add a dependency: the importer adds those where it reads the file. The sidecar leaves out a
     *  relation of the asset to its own source.
     */
    void AddReference( const CORE::CString& kind, const CORE::CString& vfsPath, const CORE::CString& via, bool optional = false );

    /** Records a reference that could not be resolved (engine content, a file that is not in the pack), once */
    void AddUnresolvedReference( const CORE::CString& kind, const CORE::CString& via, bool optional = false );

    /** Takes over the dependencies and the relations of a scene that was imported into this one (a nested model), once each */
    void MergeDependenciesOf( const CAssetScene& nested );

    bool IsJoint( UInt32 node ) const;
    bool IsAnimationTarget( UInt32 node ) const;
    bool IsLodLevel( UInt32 node ) const;
    bool IsPrefabNode( UInt32 node ) const;
    bool IsInstanceBatchNode( UInt32 node ) const;     /**< whether an instance batch is attached to the node */
    bool IsGroomNode( UInt32 node ) const;             /**< whether a groom sits on the node */
    bool IsClothColliderNode( UInt32 node ) const;     /**< whether a cloth collides with the colliders of the node */
    bool IsBakedLightingNode( UInt32 node ) const;     /**< whether a lightmap binding or a reflection probe names the node */

    /** Whether 'node' is 'ancestor' or below it */
    bool IsInSubtree( UInt32 node, UInt32 ancestor ) const;

    /**
     *  Copies the node 'root' and everything below it under 'newParent' (-1 for a root node); 'newRoot' receives the
     *  index of the copy of 'root'. The copies have the names, transforms, meshes, light, particle system, terrain and decal
     *  indices (shared, not copied), colliders, prefab instances (with their overrides), extras and morph weights of
     *  the originals. The baked lighting, the look volumes and the runtime virtual texture volumes are not copied: a lightmap binding belongs to one placement and a volume to one box. A LOD group with a level in the subtree is copied as a new group whose levels in the subtree are
     *  the copied nodes. Animation channels, sockets and instance batches are not copied. A subtree that holds a skin
     *  is refused, as is a root or a parent that is not a node: false, and the scene is unchanged.
     */
    bool CloneSubtree( UInt32 root, Int32 newParent, UInt32& newRoot );

    /**
     *  Moves 'node' with everything below it under 'newParent' (-1 for a root node), at the end of its children; the
     *  local transform is kept. A node that is not a node, a parent that is not a node, or a parent that is in the
     *  subtree of 'node' leaves the scene unchanged.
     */
    void SetParent( UInt32 node, Int32 newParent );

    /**
     *  Removes the nodes and everything below them. Every reference to a node is updated: parents, children, the root
     *  nodes, the joints and roots of skins (a removed joint leaves its skin), the joint indices of the submeshes of a
     *  skinned mesh (an influence of a removed joint becomes joint 0 with weight 0, and a vertex that lost weight that
     *  way is normalised again), animation channels (the channels of a removed node go), LOD levels and prefabs (those
     *  of a removed node go), look volumes (the volume of a removed node goes), runtime virtual texture volumes (the volume of a removed node goes; a removed terrain node leaves the
     *  volume without terrain), cloths (the collider nodes go; the joints
     *  of the simulation skinning follow the skin like those of a mesh), grooms (the groom of a removed node goes; the
     *  binding joints follow the skin), rig logics (a joint of the rig that left the skin has no joint) and baked lighting
     *  (the lightmap bindings and reflection probes of a removed node and the bindings of a removed instance batch go) and
     *  sequences (CAssetSequence::RemapNodes).
     *  The number of nodes removed.
     */
    UInt32 RemoveNodes( const TUInt32Set& nodesToRemove );

    /**
     *  Removes the m_meshes; nodes, colliders and particle systems that used them use none. A cloth of a removed mesh goes;
     *  a groom that used one as cards or helmet mesh uses none and one that was bound to it is unbound. The number removed
     */
    UInt32 RemoveMeshes( const TUInt32Set& meshesToRemove );

    /** Removes meshes that no node, collider, particle system, instance batch, cloth or groom uses; the number removed */
    UInt32 RemoveUnusedMeshes( void );

    /** Removes the materials; submeshes and particle systems that used them use none. The number removed */
    UInt32 RemoveMaterials( const TUInt32Set& materialsToRemove );

    /** Removes materials that no submesh and no particle system uses; the number removed */
    UInt32 RemoveUnusedMaterials( void );

    /**
     *  Removes the grass types. The detail layers of the terrains that used a removed grass type use none (-1), the
     *  others are renumbered. The number removed
     */
    UInt32 RemoveGrassTypes( const TUInt32Set& grassTypesToRemove );

    /** Whether a node, a collider, a particle system, an instance batch, a cloth or a groom (as cards, helmet or binding target) uses the mesh */
    bool IsMeshUsed( UInt32 mesh ) const;

    /** Removes the subsurface profiles that no material extension names; the number removed. The indices in the extensions and in the graphs are renumbered */
    UInt32 RemoveUnusedSubsurfaceProfiles( void );

    /** Removes the light profiles that no light uses; the number removed. CAssetLight::lightProfile is renumbered */
    UInt32 RemoveUnusedLightProfiles( void );

    /** Removes the graphs that no material names; the number removed */
    UInt32 RemoveUnusedMaterialGraphs( void );

    /**
     *  Keeps the graph by its hash (CAssetMaterialGraph::GetHash(), which leaves out the name) and returns the hash; a graph
     *  that is there already is not added twice
     */
    CORE::CString AddMaterialGraph( const CAssetMaterialGraph& graph );

    /** Gives the material the graph: AddMaterialGraph() and the extension GUCEF_material_graph with the hash. False when the material does not exist */
    bool SetMaterialGraph( UInt32 material, const CAssetMaterialGraph& graph );

    /** Removes textures that no material uses; the number removed */
    UInt32 RemoveUnusedTextures( void );

    /** Changes the material of every submesh and particle system that uses 'from' to 'to' */
    void ReplaceMaterial( UInt32 from, UInt32 to );

    UInt32 GetTriangleCount( void ) const;
    UInt32 GetVertexCount( void ) const;

    /** The bits of the active hidden face sets */
    UInt32 GetActiveHiddenFaceMask( void ) const;

    /** Whether an active hidden face set hides the triangles of the submesh */
    bool IsHiddenByActiveSet( const CAssetSubMesh& subMesh ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */
