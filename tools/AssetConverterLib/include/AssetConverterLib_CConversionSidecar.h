/*
 *  AssetConverterLib: the sidecar of an asset of the intermediate: what glTF cannot hold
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

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H
#include "AssetConverterLib_CConversionReportEntry.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORTENTRY_H ? */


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

class CAssetPackContext;

/*-------------------------------------------------------------------------*/

/**
 *  The sidecar <asset>.conversion.json next to the glTF of an asset: everything the intermediate keeps that glTF
 *  cannot hold, written deterministically (CCanonicalJson, no times):
 *
 *  - "provenance": pack, asset path, source format and version, source id, engine, importer and converter versions;
 *  - "licenceRecord": the identifier of the licence record of the pack;
 *  - "settings": the effective settings, and "settingsLayers": the layers that made them;
 *  - "normalisation": what the normalisation did;
 *  - "materials": the resolved values with the source material (shader and every original property);
 *  - "textures": sources (paths in the pack), operation chains and baked files (relative to the intermediate);
 *  - "environment" (only when the asset has one): the CAssetEnvironment, with "sunNodeName" next to "sunNode";
 *  - "cameras" (only when the asset has them): every CAssetCamera, in the order of the glTF cameras, with "node" and "nodeIndex",
 *    the first node that carries it;
 *  - "sequences" (only when the asset has them): every CAssetSequence, in the order of the scene, with "nodeName" next to
 *    "node", the node of the sequence actor; the nodes the tracks name are indices into the nodes of the scene;
 *  - "lights" (rect lights with their sizes), "colliders" (per node), "lodGroups", "prefabs" with the overrides of nested instances, "extras";
 *  - "hiddenFaceSets" (only when the asset has them): every CAssetHiddenFaceSet; the glTF primitives name their sets in
 *    the extras ("gucefHiddenBy");
 *  - "particles" (only when the asset has particle systems): every CAssetParticleSystem with "node" and "nodeIndex",
 *    the node it is attached to (the glTF node has "gucefParticleSystem" with the index into this list in its extras);
 *  - "terrains" (only when the asset has terrains): every CAssetTerrain with "node" and "nodeIndex", the node it is attached
 *    to (the glTF node has "gucefTerrain" with the index into this list in its extras); each layer has "materialName";
 *  - "foliageTypes", "grassTypes" (only when the asset has them): every CAssetFoliageType and CAssetGrassType, in the order
 *    of the scene (CAssetInstanceBatch::foliageType indexes "foliageTypes");
 *  - "dataObjects" (only when the asset has them): every CAssetDataObject, in the order of the scene, the targets of
 *    their references as paths in the pack;
 *  - "instanceBatches" (only when the asset has them): the metadata of every CAssetInstanceBatch (not its transforms:
 *    those are in the buffer of the glTF, in the node extension GUCEF_instance_batch with the index into this list) with
 *    "count" and "nodeName" next to "node";
 *  - "decals" (only when the asset has them): every CAssetDecal, in the order of the scene (the glTF node extension
 *    GUCEF_decal and CAssetNode::decal hold the index into this list), with "materialName" next to "material";
 *  - "physicalMaterials" (only when the asset has them): every CAssetPhysicalMaterial in the order of the scene; a collider
 *    names its material by index ("physicalMaterial" in "colliders", only when it has one);
 *  - "subsurfaceProfiles", "lightProfiles", "parameterCollections", "curves" (each only when the asset has them): every
 *    CAssetSubsurfaceProfile, CAssetLightProfile, CAssetParameterCollection and CAssetCurve in the order of the scene
 *    (the extension GUCEF_materials_shading and CAssetLight::lightProfile hold the index into these lists); a light with a light
 *    function material has "lightFunctionMaterialName" next to "lightFunctionMaterial" in "lights";
 *  - "lookVolumes" (only when the asset has them): every CAssetLookVolume with "nodeName" next to "node";
 *  - "runtimeVirtualTextureVolumes" (only when the asset has them): every CAssetRuntimeVirtualTextureVolume with "nodeName" next to "node" and "terrainNodeName" next to "terrainNode" (when it has a terrain);
 *  - "cloths", "grooms", "rigLogics" (each only when the asset has them): the facts of every CAssetCloth, CAssetGroom and
 *    CAssetRigLogic in the order of the scene, without their arrays (those are in the buffer of the glTF, in the root
 *    extensions GUCEF_cloth, GUCEF_groom and GUCEF_rig_logic, entry i for element i);
 *  - "bakedLighting" (only when the asset has baked lighting): the facts of CAssetBakedLighting with its pages, bindings,
 *    reflection probes and probe fields, without the arrays of the bindings (instance biases) and of the probe fields (those
 *    are in the buffer of the glTF, in the root extension GUCEF_baked_lighting, entry i for element i; the node of a binding
 *    has "gucefLightmapBinding" with the index of its first binding in its extras);
 *  - "animationGraphs" (only when the asset has them): the facts of every CAssetAnimationGraph;
 *  - "audioEffects" and "soundEmitters" (only when the asset has them): every CAssetAudioEffect and CAssetSoundEmitter
 *    (the emitters with "node" as index and "nodeName", "particleSystem" as index into "particles");
 *  - "lossySteps": every approximation and skipped item of the report of the asset;
 *  - "rig" (only when the asset has rig facts, CAssetScene::rig): "roles" (bone name to role) and "edits" (the rig edit
 *    document that was applied and the outcome of each operation, CRigEditPostProcessor) and "animation" (the
 *    skeletons, rig mappings and clips written for a skinned asset, CAssetAnimationExporter);
 *  - "summary": counts, bounds, bones and clips (CAssetSceneSummary), for the fidelity tests;
 *  - "dependencies": the files the import read besides the source (paths in the pack);
 *  - "relations": the normalized relations of the asset (CAssetReference), targets as paths
 *    in the pack, in the canonical order.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CConversionSidecar
{
    public:

    /** <intermediate>/<asset path without its extension>.conversion.json */
    static CORE::CString GetPath( const CORE::CString& intermediateDir, const CORE::CString& assetPath );

    /** The intermediate folder of the sidecar of an asset; empty when the path is not that of its sidecar */
    static CORE::CString GetIntermediateDir( const CORE::CString& sidecarPath, const CORE::CString& assetPath );

    static void Build( const CAssetScene& scene                     ,
                       const CConversionReportEntry& entry          ,
                       const CORE::CString::StringVector& layers    ,
                       const CORE::CString& licenceRecordId         ,
                       const CAssetPackContext& context             ,
                       const CORE::CString& intermediateDir         ,
                       CORE::CDataNode& sidecar                     );

    /**
     *  Reads the "particles" list of a sidecar into 'systems' (in the order of the list, so the indices are those of
     *  the glTF node extras). 'nodes' receives the node index of each system (-1 when it has none). False when an entry
     *  cannot be read; a sidecar without the list gives an empty result.
     */
    static bool ReadParticleSystems( const CORE::CDataNode& sidecar                            ,
                                     GUCEF::vector< CAssetParticleSystem >& systems             ,
                                     GUCEF::vector< Int32 >& nodes                              );

    /**
     *  Reads the "gasSimulations" list of a sidecar into 'simulations' (in the order of the list). 'nodes' receives the
     *  node index of each simulation (-1 when it has none). False when an entry cannot be read; a sidecar without the
     *  list gives an empty result.
     */
    static bool ReadGasSimulations( const CORE::CDataNode& sidecar                   ,
                                    GUCEF::vector< CAssetGasSimulation >& simulations ,
                                    GUCEF::vector< Int32 >& nodes                    );

    /**
     *  Reads the "lights" list of a sidecar (in the order of the glTF lights). The sidecar keeps the light types glTF has
     *  no place for (rect) and the sizes of the sources. False when an entry cannot be read; a sidecar without the list
     *  gives an empty result.
     */
    static bool ReadLights( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetLight >& lights );

    /** Reads the "cameras" list of a sidecar (in the order of the glTF cameras); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadCameras( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetCamera >& cameras );

    /** Reads the "sequences" list of a sidecar (in the order of the scene); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadSequences( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetSequence >& sequences );

    /** Reads the "environment" entry of a sidecar; a sidecar without it gives an empty environment. False when it cannot be read */
    static bool ReadEnvironment( const CORE::CDataNode& sidecar, CAssetEnvironment& environment );

    /**
     *  Reads the "terrains" list of a sidecar into 'terrains' (in the order of the list, so the indices are those of the
     *  glTF node extras). 'nodes' receives the node index of each terrain (-1 when it has none). False when an entry
     *  cannot be read; a sidecar without the list gives an empty result.
     */
    static bool ReadTerrains( const CORE::CDataNode& sidecar                    ,
                              GUCEF::vector< CAssetTerrain >& terrains          ,
                              GUCEF::vector< Int32 >& nodes                     );

    /**
     *  Reads the "foliageTypes" and "grassTypes" lists of a sidecar (in the order of the lists, so the indices of
     *  CAssetInstanceBatch::foliageType hold). False when an entry cannot be read; a sidecar without the lists gives
     *  empty results.
     */
    static bool ReadFoliageTypes( const CORE::CDataNode& sidecar                         ,
                                  CAssetFoliageType::TFoliageTypeVector& types           ,
                                  CAssetGrassType::TGrassTypeVector& grassTypes          );

    /**
     *  Reads the "lodGroups" list of a sidecar into 'groups': the levels are the nodes of 'scene' with the names the
     *  sidecar holds (the first node of that name; a level whose node is not in the scene is left out), with the generated
     *  levels and the settings of the group. Groups without any level node are left out. False when an entry cannot be read.
     */
    static bool ReadLodGroups( const CORE::CDataNode& sidecar, const CAssetScene& scene, GUCEF::vector< CAssetLodGroup >& groups );

    /** Reads the "dataObjects" list of a sidecar (in the order of the list); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadDataObjects( const CORE::CDataNode& sidecar, CAssetDataObject::TDataObjectVector& objects );

    /**
     *  Reads the "instanceBatches" list of a sidecar: the metadata of every batch, without its transforms (in the order
     *  of the list, so the indices are those of the glTF node extension). False when an entry cannot be read; a sidecar
     *  without the list gives an empty result.
     */
    static bool ReadInstanceBatches( const CORE::CDataNode& sidecar                      ,
                                     CAssetInstanceBatch::TInstanceBatchVector& batches  );

    /** Reads the "decals" list of a sidecar (in the order of the list, so the indices are those of the glTF node extension); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadDecals( const CORE::CDataNode& sidecar, CAssetDecal::TDecalVector& decals );

    /**
     *  Reads the "sockets" list of a sidecar. The nodes are found by their name in 'scene', as the indices of an intermediate that is read back are
     *  not those of the model that wrote it. False when an entry names no node of the scene: that socket is left out
     */
    static bool ReadSockets( const CORE::CDataNode& sidecar, const CAssetScene& scene, CAssetSocket::TSocketVector& sockets );

    /** Reads the "subsurfaceProfiles", "lightProfiles", "parameterCollections" and "curves" lists of a sidecar; a sidecar without the list gives an empty result. False when an entry cannot be read */
    static bool ReadSubsurfaceProfiles( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetSubsurfaceProfile >& profiles );

    /** Reads the "physicalMaterials" list of a sidecar (the order of the list is that of CAssetCollider::physicalMaterial); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadPhysicalMaterials( const CORE::CDataNode& sidecar, CAssetPhysicalMaterial::TPhysicalMaterialVector& materials );
    static bool ReadLightProfiles( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetLightProfile >& profiles );
    static bool ReadParameterCollections( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetParameterCollection >& collections );
    static bool ReadCurves( const CORE::CDataNode& sidecar, GUCEF::vector< CAssetCurve >& curves );

    /**
     *  Reads the "cloths", "grooms" and "rigLogics" lists of a sidecar (in the order of the lists, so the indices are those
     *  of the glTF extensions GUCEF_cloth, GUCEF_groom and GUCEF_rig_logic): the facts of every entry with its groups, weight
     *  maps and joint groups made empty, one per written entry, for the arrays of the extension (assetpluginGLTF) to fill by
     *  position. A sidecar without the list gives an empty result. False when an entry lacks a member that Serialize writes
     *  always (a damaged sidecar); the entries are still returned, as far as they could be read.
     */
    static bool ReadCloths( const CORE::CDataNode& sidecar, CAssetCloth::TClothVector& cloths );
    static bool ReadGrooms( const CORE::CDataNode& sidecar, CAssetGroom::TGroomVector& grooms );
    static bool ReadRigLogics( const CORE::CDataNode& sidecar, CAssetRigLogic::TRigLogicVector& rigLogics );

    /**
     *  Reads the "bakedLighting" block of a sidecar: pages, bindings, reflection probes and probe fields without their
     *  arrays (one binding and one field per written entry, for the arrays of the extension to fill by position). A sidecar
     *  without the block gives an empty result. False when an entry cannot be read; the entries that can be are returned.
     */
    static bool ReadBakedLighting( const CORE::CDataNode& sidecar, CAssetBakedLighting& bakedLighting );

    /** Reads the "lookVolumes" list of a sidecar (the node index in 'node'); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadLookVolumes( const CORE::CDataNode& sidecar, CAssetLookVolume::TLookVolumeVector& volumes );

    /** Reads the "runtimeVirtualTextureVolumes" list of a sidecar (the node indices in 'node' and 'terrainNode'); a sidecar without it gives an empty result. False when an entry cannot be read */
    static bool ReadRuntimeVirtualTextureVolumes( const CORE::CDataNode& sidecar, CAssetRuntimeVirtualTextureVolume::TRuntimeVirtualTextureVolumeVector& volumes );

    /**
     *  Reads the "audioEffects" list of a sidecar; a sidecar without it gives an empty result. False when an entry cannot be read. The clips are
     *  as the sidecar has them: relative to the intermediate folder. With 'intermediateDir' they are the VFS paths of the files below that folder
     */
    static bool ReadAudioEffects( const CORE::CDataNode& sidecar, CAssetAudioEffect::TAudioEffectVector& effects, const CORE::CString& intermediateDir = CORE::CString::Empty );

    /**
     *  Where a file is that a sidecar or a record of the converter names: at its path, else below the intermediate folder with as much of the end of
     *  the path as there is a file for. A conversion can record the folder it worked in before its files were put in place. Empty when there is none
     */
    static CORE::CString LocateFile( const CORE::CString& intermediateDir, const CORE::CString& recordedPath );

    /** Reads the "soundEmitters" list of a sidecar (node index in 'node'); a sidecar without it gives an empty result */
    static bool ReadSoundEmitters( const CORE::CDataNode& sidecar, CAssetSoundEmitter::TSoundEmitterVector& emitters );

    /**
     *  The normalized relations of the asset: the references the importer recorded, with their targets as paths in the
     *  pack, and, as the safety net, every dependency of the import that the importer did not record (usesFile for .meta and
     *  .import files, dependsOn else). Targets outside the pack and the asset itself are left out. Canonical order.
     */
    static void BuildRelations( const CAssetScene& scene                    ,
                                const CAssetPackContext& context            ,
                                const CORE::CString& assetPath              ,
                                CAssetReference::TReferenceVector& relations );

    /** Reads the "relations" of a sidecar; a sidecar without them gives an empty list. False when an entry cannot be read */
    static bool ReadRelations( const CORE::CDataNode& sidecar, CAssetReference::TReferenceVector& relations );

    private:

    CConversionSidecar( void );
    ~CConversionSidecar();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */
