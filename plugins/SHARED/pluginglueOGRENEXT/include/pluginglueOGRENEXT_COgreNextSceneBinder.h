/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#include "pluginglueOGRENEXT_COgreNextBakedLighting.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTBAKEDLIGHTING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#include "pluginglueOGRENEXT_COgreNextInstanceBuilder.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCEBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRENEXT_COgreNextRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace SFX { class CLevelSequenceDefinition; }

namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIOgreNextTerrain;
class CIOgreNextTerrainFactory;
class CLevelSequencePlayer;

/*-------------------------------------------------------------------------*/

/**
 *  Puts to use everything that the cooker writes beside a scene "<stem>.scene.json": what COgreNextSceneExtras does, and the files that the user
 *  data of the document names, from the resource group of the scene. The application calls it around the import, as COgreNextSceneExtras:
 *
 *    - Load(), and GetExtras().ImportMeshes() before the import
 *    - Apply() after the import
 *    - Update() every frame, Clear() before the scene, the scene manager or the resource groups go
 *
 *  Apply() does, in this order:
 *
 *    - the extras of the scene and of its prefabs
 *    - FEATURE_COLLECTIONS: the parameter collections "*.gupmpc.*" in the folder of the scene are the defaults of the material graphs
 *      (COgreNextGraphMaterials::LoadCollection())
 *    - FEATURE_WIND: the first node with the user data "wind" that is no point wind sets the collection "gucef:wind"; it blows along the -Z axis of the node
 *    - FEATURE_INSTANCES: the batches that nodes name with "instanceBatchFile" and "instanceBatch" (COgreNextInstanceBuilder), unless the nodes of
 *      the instances are in the scene
 *    - FEATURE_BAKED_LIGHTING: the scene user data "sceneBakedLighting" with its file of probes (COgreNextBakedLighting)
 *    - FEATURE_LIGHT_PROFILES: the user data "lightProfile" of the nodes with lights (COgreNextLightProfiles)
 *    - FEATURE_SEQUENCES: the scene user data "sequences", names joined by ";": a CLevelSequencePlayer each, with the definitions of its sub
 *      sequences. One with autoPlay plays; Update() advances those that play. The application gets the notifications of a player, camera cuts for example
 *    - FEATURE_TERRAINS: the terrains whose definitions nodes name with "terrain", made by the factory of COgreNextTerrainFactories
 *      (OgreNextPlugin_GucefTerrain). A terrain lies at the place of its node, moved by "terrainOffsetX" and "terrainOffsetZ"; it is not turned and has the
 *      size of its definition. Update() chooses its detail for the camera
 *    - FEATURE_VIRTUAL_TEXTURES: the "runtimeVirtualTextureVolumes" of the document, the first COgreNextRuntimeVirtualTexture::MaxVolumes of them. Their textures are made and
 *      drawn by Update() from the time on when a material samples one (COgreNextRuntimeVirtualTexture::SetSampling() with the index of FindVirtualTexture())
 *    - FEATURE_LOOK: the scene user data "sceneLook" with the target and the camera of SetTarget() (COgreNextSceneLook)
 *    - FEATURE_WARM_UP: with a look, the first Update() draws all objects once, so their shaders are made then (COgreNextSceneWarmUp)
 *
 *  The features are on at first. What is not there or cannot be done is left out and listed in GetProblems(), with the problems of the extras.
 *  Baked light, profiles, wind and collections need the PBS of GUCEF (COgreNextHlmsPbs). Use from the thread that renders, with a
 *  COgreNextRenderContextScope as for every other work on the scene.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSceneBinder
{
    public:

    enum EFeature
    {
        FEATURE_COLLECTIONS = 0,
        FEATURE_WIND,
        FEATURE_INSTANCES,
        FEATURE_BAKED_LIGHTING,
        FEATURE_LIGHT_PROFILES,
        FEATURE_SEQUENCES,
        FEATURE_TERRAINS,
        FEATURE_VIRTUAL_TEXTURES,
        FEATURE_LOOK,
        FEATURE_WARM_UP,
        FEATURE_COUNT
    };

    enum EDefaults
    {
        MaxSequenceDepth = 16,                  /**< the sub sequences in sub sequences whose definitions are read */
        DefaultVirtualTextureLevels = 4,        /**< of a volume that names none */
        DefaultVirtualTextureResolution = 1024
    };

    COgreNextSceneBinder( void );

    ~COgreNextSceneBinder();

    /** Before Apply() */
    void Enable( EFeature feature, bool enabled );

    bool IsEnabled( EFeature feature ) const;

    /** What the look is drawn into and with which camera; without them there is no look. Before Apply(). 'shadowNode' is empty for none */
    void SetTarget( Ogre::TextureGpu* target, Ogre::Camera* camera, const CORE::CString& shadowNode );

    /** Reads the documents of the scene, see COgreNextSceneExtras::Load() */
    bool Load( const CORE::CString& sceneName, const CORE::CString& group, const CORE::CString& meshGroup );

    /** After the import below 'dynamicRoot' and 'staticRoot' (may be NULL). 'importer' reads prefabs and the scenes among the meshes of batches, during the
     *  call only. What an earlier call made goes first, out of the scene manager of that call, which has to exist
     *  still */
    void Apply( Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot, CIOgreNextSceneImporter* importer );

    /** Before a frame, with the time since the last one. 'camera' chooses the levels of detail, NULL leaves them */
    void Update( const Ogre::Camera* camera, Float32 deltaSeconds );

    /** Takes what was made out of the scene and forgets the documents */
    void Clear( void );

    /**
     *  Destroys a resource group with what its files made outside of it: datablocks and templates of particle systems. OgreNext keeps those when a
     *  group goes, and refuses their files when the group is made again. Call it after the scenes of the group are gone; a datablock that is on an
     *  object stays, with a warning
     */
    static void DestroyResourceGroup( const CORE::CString& group );

    COgreNextSceneExtras& GetExtras( void );
    const COgreNextSceneExtras& GetExtras( void ) const;

    /** Not created without the feature or the user data. Its settings that are to be made before Create() are to be made before Apply() */
    COgreNextSceneLook& GetLook( void );

    /** NULL without baked light */
    COgreNextBakedLighting* GetBakedLighting( void );

    /** NULL before Apply() */
    const COgreNextInstanceBuilder* GetInstances( void ) const;

    UInt32 GetSequenceCount( void ) const;

    /** NULL when the index is out of range */
    CLevelSequencePlayer* GetSequencePlayer( UInt32 index ) const;

    /** Not created before a material samples a volume */
    COgreNextRuntimeVirtualTexture& GetVirtualTextures( void );

    /** The index of a runtime virtual texture volume of the scene, -1 when it has none of the name */
    Int32 FindVirtualTexture( const CORE::CString& name ) const;

    /** The name of the node whose wind blows, empty for none */
    const CORE::CString& GetWindNode( void ) const;

    UInt32 GetTerrainCount( void ) const;

    /** NULL when the index is out of range */
    CIOgreNextTerrain* GetTerrain( UInt32 index ) const;

    /** The node that names a terrain, NULL when the index is out of range */
    Ogre::SceneNode* GetTerrainNode( UInt32 index ) const;

    /** What GetProblems() has about terrains */
    const CORE::CString::StringVector& GetTerrainProblems( void ) const;

    /** The number of lights that got a profile */
    UInt32 GetProfileLightCount( void ) const;

    /** What was left out or could not be done, as text */
    const CORE::CString::StringVector& GetProblems( void ) const;

    private:

    /** A volume of the document: plain data */
    class CVirtualTexture
    {
        public:

        CORE::CString name;
        COgreNextVirtualTextureVolume volume;
        UInt32 mipCount;
        bool isCompressed;
        bool hasSurface;
        bool hasHeight;
    };

    typedef GUCEF::vector< CVirtualTexture > TVirtualTextureVector;

    /** Takes what Apply() made out of the scene */
    void Detach( void );
    void AddProblem( const CORE::CString& problem );
    void ApplyCollections( COgreNextHlmsPbs& hlms );
    void ApplyWind( COgreNextHlmsPbs& hlms );
    void ApplyInstances( Ogre::SceneManager& sceneManager, CIOgreNextSceneImporter* importer, const MATERIAL::CBakedLightingDefinition& bakedLighting );
    bool ReadBakedLighting( const CORE::CString& file, MATERIAL::CBakedLightingDefinition& definition );
    void ApplyBakedLighting( Ogre::SceneManager& sceneManager, COgreNextHlmsPbs& hlms, const CORE::CString& file, const MATERIAL::CBakedLightingDefinition& definition );
    void ApplyLightProfiles( COgreNextHlmsPbs& hlms );
    void ApplySequences( Ogre::SceneManager& sceneManager, const CORE::CString& files );
    bool ReadSubSequences( const SFX::CLevelSequenceDefinition& definition, UInt32 depth, CORE::CString::StringVector& known, CLevelSequencePlayer& player );
    void ApplyTerrains( Ogre::SceneManager& sceneManager );
    void ApplyVirtualTextures( const CORE::CDataNode& document, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode* staticRoot );
    bool CreateVirtualTextures( COgreNextHlmsPbs& hlms, CORE::CString& problem );
    void UpdateVirtualTextures( const Ogre::Camera& camera );
    void ApplyLook( Ogre::SceneManager& sceneManager, const CORE::CString& file );

    static void SetWind( COgreNextHlmsPbs& hlms, const Ogre::Vector3& direction, Float32 strength, Float32 speed, Float32 minGust, Float32 maxGust );

    COgreNextSceneBinder( const COgreNextSceneBinder& src );             /**< not implemented */
    COgreNextSceneBinder& operator=( const COgreNextSceneBinder& src );  /**< not implemented */

    private:

    bool m_features[ FEATURE_COUNT ];
    bool m_isWarm;                                          /**< whether the objects were drawn once */
    CORE::CString m_sceneName;
    CORE::CString m_group;
    Ogre::TextureGpu* m_target;
    Ogre::Camera* m_camera;
    CORE::CString m_shadowNode;
    COgreNextSceneExtras m_extras;
    COgreNextInstanceBuilder* m_instances;
    COgreNextBakedLighting* m_bakedLighting;
    COgreNextSceneLook m_look;
    Ogre::SceneManager* m_sceneManager;
    CIOgreNextTerrainFactory* m_terrainFactory;             /**< the one that made the terrains */
    GUCEF::vector< CIOgreNextTerrain* > m_terrains;
    GUCEF::vector< Ogre::SceneNode* > m_terrainNodes;       /**< of the terrains */
    CORE::CString::StringVector m_terrainProblems;
    TVirtualTextureVector m_virtualTextureVolumes;
    COgreNextRuntimeVirtualTexture m_virtualTextures;
    UInt32 m_checkedExtensions;                             /**< the change count of the extensions when they were last searched for samplers */
    bool m_isSampled;
    GUCEF::vector< CLevelSequencePlayer* > m_sequences;
    GUCEF::vector< Ogre::Light* > m_profileLights;
    CORE::CString m_windNode;
    CORE::CString::StringVector m_problems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEBINDER_H ? */
