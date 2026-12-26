/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#include "assetcookerOGRECOMMON_CAssetLodPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETLODPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#include "assetcookerOGRECOMMON_CAudioCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#include "assetcookerOGRECOMMON_CParticleMeshEntryOutput.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#include "assetcookerOGRECOMMON_CSequenceCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#include "assetcookerOGRECOMMON_CMaterialNameRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#include "assetcookerOGRENEXT_CMaterialGraphSet.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALGRAPHSET_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H
#include "assetcookerOGRENEXT_CSceneFormatWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H
#include "assetcookerOGRECOMMON_CGupSceneWriter.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CGUPSCENEWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H
#include "assetcookerOGRENEXT_CSceneExtrasWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

class CImpostorCook;
class CMeshCooker;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cooks one asset of a pack to the runtime files of OgreNext, in the folder of the asset below the output folder:
 *
 *    <mesh>.mesh, <skin>.skeleton          meshes with their levels of detail, in the v2 format, those with morph targets in the
 *                                          v1 format (CMeshCooker), and the skeletons with their clips
 *    <mesh>_impostor.*                     the impostor of the meshes above a radius, by the LOD rules (CImpostorCook)
 *    <stem>.material.json                  the datablocks of the materials and particle systems
 *    <stem>.particle                       the particle system templates
 *    <stem>.gupvfx, <stem>.gupsfx, audio   the effect of the particle systems and gas, and the sounds
 *    <stem>.scene.json                     the scene, in the SceneFormat of OgreNext; one per prefab too
 *    <stem>.scene.gucef.json               what SceneFormat cannot express (CSceneExtrasWriter); one per prefab too
 *    <stem>.collision.json/.bin            the colliders
 *    <stem>.<terrain>.gupterrain.json      the terrains with their heights, layers, blend images and holes (CTerrainCooker)
 *    data files                            data objects, light profiles, rig logic, cloth and hair, the files the cooker
 *                                          for Ogre 1.x writes too
 *
 *  The instances of instance batches and foliage are nodes with items in the scene files.
 *
 *  What of the intermediate cannot be cooked is in the report.
 */
class GUCEF_HIDDEN CAssetCook
{
    public:

    /** All of them must outlive the cook. 'profileDir' is the output folder of the profile */
    CAssetCook( const COgreNextCookEnvironment& environment                 ,
                const ASSETCONVERTER::CCookSettings& settings               ,
                const ASSETCONVERTER::CCookSettings::SAsset& asset          ,
                const CORE::CString& profileDir                             ,
                ASSETCONVERTER::CTextureCooker& textures                    ,
                OGRECOMMON::CMaterialNameRegistry* materialNames            ,
                ASSETCONVERTER::CConversionReport& report                   );

    ~CAssetCook();

    /** False when something of the asset that should have been cooked could not be */
    bool Cook( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar );

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::map< UInt32, CORE::CString > TMeshNameMap;

    class SCookedMesh
    {
        public:

        UInt32 mesh;
        Int32 skin;
        CORE::CString name;                                 /**< empty when it cannot be cooked */
        CORE::CString::StringVector morphTargets;           /**< a name per morph target */
        bool restWeightsBaked;
        OGRECOMMON::CLodTable::TLevelVector levelMeshes;    /**< the levels of detail that are meshes of their own */
        UInt32 shadowLevel;                                 /**< the finest level that casts shadows */
    };

    /** The mesh of a node and its levels of detail, cooked once per mesh and skin; the index in m_meshes */
    size_t CookMesh( UInt32 node, Int32 skin );

    /** A mesh with its authored levels, those of the nodes; the index in m_meshes */
    size_t CookMesh( UInt32 mesh, Int32 skin, const TUInt32Vector& levelNodes, const OGRECOMMON::CLodTable::TLevelVector& levels );

    /** A name for a file of a mesh that no other file of the asset has */
    CORE::CString MakeMeshFileName( UInt32 mesh );

    /** The files and materials of the meshes that a mesh particle system shows, one entry each. Adds them to m_particleMeshes, which are cooked after the meshes of the nodes */
    void PlanParticleMeshes( const ASSETCONVERTER::CAssetParticleSystem& system, GUCEF::vector< OGRECOMMON::CParticleMeshEntryOutput >& outputs );

    /** The skin of a node that shows a skinned mesh, -1 for others */
    Int32 GetSkin( UInt32 node ) const;

    /** Whether the bones of two skins are the same, so that a mesh of the one goes with the skeleton of the other */
    bool HasSameBones( Int32 skin, Int32 otherSkin ) const;

    void CookSkeletons( void );

    /** Reads the rules of the impostors */
    void PrepareImpostors( void );

    /** Adds the impostor of a cooked mesh to its levels when the rules give it one */
    void CookImpostor( const CMeshCooker& cooker, SCookedMesh& cooked, CORE::CString::StringVector& references );

    /** The graphs of the materials with their textures, collections and profiles */
    void CookGraphs( const CORE::CDataNode& sidecar );

    void CookParticlesAndSounds( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras );

    void CookScenes( const CORE::CDataNode& sidecar, CSceneFormatWriter& format, CSceneExtrasWriter& extras );

    /** The files that are the same for both Ogre lines, with the node properties that name them */
    void CookRuntimeData( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras );

    /** The files that name nodes of the scene file: the look, the baked lighting, the sequences and the virtual texture volumes */
    void CookSceneData( const CORE::CDataNode& sidecar, const CSceneFormatWriter::TNameMap& nodeNames, CSceneExtrasWriter& extras );

    /** The foliage types and, unless the instances are nodes only, the instance batches; true when the instances are nodes of the scene files */
    bool CookFoliage( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras );

    CORE::CString GetDataCodec( void ) const;

    /** The instances of the instance batches, as nodes of the scene files */
    void CookInstances( const CORE::CDataNode& sidecar, CSceneFormatWriter& format );

    static bool WriteDataFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    /** A texture that a shared cook step has cooked itself */
    static void ReportFile( void* context, const CORE::CString& name, const CORE::CString::StringVector& references );

    void CookColliders( const CORE::CString& sceneName, const CSceneFormatWriter::TNameMap& nodeNames );

    /** The terrains with their layers, blend images and holes; after CookFoliage(), whose grass types they name */
    void CookTerrains( const CORE::CDataNode& sidecar, CSceneExtrasWriter& extras );

    bool WriteExtras( const CORE::CString& sceneName, const CSceneFormatWriter& format, const ASSETCONVERTER::CAssetPrefab* prefab, bool isScene, CSceneExtrasWriter& extras, CORE::CString& extrasName );

    bool WriteBytes( const CORE::CString& name, const CORE::CDynamicBuffer& bytes );

    bool WriteText( const CORE::CString& name, const CORE::CString& text );

    /** The VFS path of a resource name */
    CORE::CString ToVfsPath( const CORE::CString& name ) const;

    void AddFile( const CORE::CString& name, const CORE::CString::StringVector& referenceNames );

    /** Cooks the sky texture of the environment and names its files in the extras of the scene */
    void CookSkyTexture( const ASSETCONVERTER::CAssetEnvironment& environment, CSceneExtrasWriter& extras );

    CAssetCook( const CAssetCook& src );              /**< not implemented */
    CAssetCook& operator=( const CAssetCook& src );   /**< not implemented */

    private:

    const COgreNextCookEnvironment& m_environment;
    const ASSETCONVERTER::CCookSettings& m_settings;
    const ASSETCONVERTER::CCookSettings::SAsset& m_asset;
    CORE::CString m_profileDir;
    ASSETCONVERTER::CTextureCooker& m_textures;
    ASSETCONVERTER::CConversionReport& m_report;
    OGRECOMMON::COutputNames m_names;
    OGRECOMMON::CAssetLodPlan m_lodPlan;
    const ASSETCONVERTER::CAssetScene* m_scene;
    CMaterialPlanTable* m_plans;
    CMaterialGraphSet m_graphs;
    OGRECOMMON::CSequenceCook::TMaterialNameMap m_graphMaterialNames;   /**< the cooked materials with a graph, by the material of the scene */
    CORE::CString::StringMap m_graphCollectionNames;
    OGRECOMMON::CMaterialFactors m_materialFactors;                     /**< what a sequence can move of the materials without a graph */
    CImpostorCook* m_impostor;
    CORE::CString::StringVector m_materialNames;
    CORE::CString m_defaultMaterialName;
    CORE::CString m_materialDocument;
    GUCEF::vector< CSkeletonCooker* > m_skeletons;
    CORE::CString::StringVector m_skeletonNames;
    GUCEF::vector< SCookedMesh > m_meshes;
    TMeshNameMap m_particleMeshes;              /**< the meshes that mesh particle systems show, with the names their files get */
    UInt32 m_particleCount;
    CORE::CString m_foliageFile;                /**< the foliage definition, empty when there is none */
    ASSETCONVERTER::CAssetGrassType::TGrassTypeVector m_grassTypes;
    CORE::CString::StringVector m_dataFiles;            /**< the files that the scene file of the asset references */
    OGRECOMMON::TCookedAudioEffectVector m_cookedAudio;
    ASSETCONVERTER::CAssetEnvironment m_environmentOfScene;
    bool m_skyTextureCooked;
    bool m_areBatchesWritten;                   /**< the instance batches have files of their own */
    bool m_ok;
    OGRECOMMON::CGupSceneWriter* m_gupScene;    /**< active during Cook() to emit canonical .gupscene.json alongside SceneFormat */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CASSETCOOK_H ? */
