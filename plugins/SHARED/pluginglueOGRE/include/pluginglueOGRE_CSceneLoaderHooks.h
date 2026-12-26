/*
 *  pluginglueOGRE: The runtime hooks of a loaded cooked scene: parameter collections, wind, light profiles, instance expansion,
 *  level sequences, the mesh terrain path, grass and runtime virtual textures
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H
#include "pluginglueOGRE_CGrassField.h"
#define GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSFIELD_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
#include "pluginglueOGRE_CTerrainMeshBuilder.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINMESHBUILDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#include "pluginglueOGRE_CInstanceExpansionLoader.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEEXPANSIONLOADER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRE_CRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#include "OgreVector.h"

namespace Ogre { class SceneManager; class SceneNode; class Camera; class Viewport; }
namespace GUCEF { namespace MATERIAL { class CBakedLightingData; class CBakedLightingDefinition; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

class CSceneLook;
class CBakedLightingBuilder;
class CInstanceBatchBuilder;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an application that loads a cooked DotScene does besides the scene codec: the data the cooker writes next to the scene and
 *  in its user data, put to use. The application loads the scene (the codec of OgrePlugin_DotScene) below a root node and calls
 *  the hooks around it:
 *
 *    - PrepareExpansion() before the scene is decoded (the groups and managers of the instance expansion must exist by then)
 *    - SetViewport() and SetInstanceBatches() when the application has them: the scene look needs the viewport it is drawn
 *      into, the instance batches of an application are not built again
 *    - ApplyScene() after the decode, once the transforms of the nodes are up to date
 *    - BuildMeshTerrain() / RegisterTerrain() for every terrain of the scene (a node with the user data "terrain")
 *    - ApplyVolumes() after the terrains
 *    - Update() every frame, Clear() before the scene or the scene manager goes
 *
 *  The hooks, with the data they read (resource names are those of the Ogre resource group of the scene):
 *
 *    - Parameter collections: every "<name>.gupmpc.<codec>" in the folder of the scene goes to
 *      CMaterialParameterCollectionRegistry::Load() under its resource name, the name the cooked material graphs refer to.
 *    - Wind: a node with the user data "wind" ("strength speed minGust maxGust radius pointWind", see CWindSourceCook) sets
 *      CWindSettings of COgreGlobal: the wind blows along the forward axis of the node (-Z of its derived orientation), the
 *      speed is given as the speed and as the frequency of the gusts: the source has one speed, which is the pulse frequency of
 *      a Unity WindZone (the zone has no other speed) and the speed of an Unreal wind directional source. CWindSettings is one
 *      global wind: the first source that is not a point wind is used; point winds (a radius and a falloff that "gucef:wind" does
 *      not have) and further sources are refused by name and listed in GetProblems().
 *    - Instance batches: without batches of the application (SetInstanceBatches()) the batches that nodes name with the user data
 *      "instanceBatchFile" are built, those of foliage and those of the objects of the scene that repeat a mesh.
 *    - Light profiles: CLightProfileBinder::BindScene() of the root (the user data "lightProfile" of the lights).
 *    - Instance expansion: the manifest "<folder>/<stem>.gupexp.<codec>" next to the scene "<folder>/<stem>.scene" (the scene
 *      user data "instanceExpansion" names it) is prepared before the decode, its chunks are loaded and its static geometry is
 *      built after it (CInstanceExpansionLoader). A manifest with the output "both" leaves the instance batches (CInstanceBatchBuilder)
 *      to draw the instances: the same instances are not drawn twice, the manifest is not used and GetProblems() says so.
 *    - Level sequences: the scene user data "sequences" lists the ".gupseq.<codec>" files joined by ";"; each one (and the sub
 *      sequences it names) is read, bound to the scene with a CLevelSequencePlayer and played when it has autoPlay. Update() steps
 *      the playing ones. The application listens to the events of the players (GetSequencePlayer()), for example the camera cuts.
 *    - Terrain path: ChooseTerrainPath() gives the Ogre terrain component (CTerrainBuilder) or the mesh path (CTerrainMeshBuilder):
 *      the mesh path when CTerrainBuilder::IsSupported() is false, when SSettings::terrainPath is TERRAINPATH_MESH, or for a
 *      terrain with hole pictures when SSettings::holePath is HOLEPATH_MESH (the holes then leave out geometry; on the Ogre path they are
 *      a discard in the surface shader). The mesh path hangs below its own node at the corner of the grid, unrotated and unscaled as the Ogre path.
 *    - Grass: RegisterTerrain() attaches a CGrassField to a terrain that has grass maps or layer grass links; the foliage
 *      definitions are read from the resource group. Update() pages the cells for the camera.
 *    - Baked lighting: the scene user data "sceneBakedLighting" names the ".gupbake.<codec>" file (the codec is the last extension
 *      of the name, a name that ends in ".gupbake" is JSON) of the resource group; its ".gupprobes" companion is read when it names
 *      one. CBakedLightingBuilder applies it: lightmap pages to the entities of the nodes they name, to the instance batches
 *      of SetInstanceBatches(), probes and reflection probes, the masks of the baked and mixed lights. What is left out, with the
 *      node, light, batch or file it concerns, is listed in GetProblems(): a texture that is not in the resource group (the
 *      bindings that use the page), a node that is not in the scene or has no entity or lacks the level of detail, a
 *      light that is not there, a reflection probe without its node or cube, a probe field beyond the first (the runtime
 *      samples one field), a binding that needs probes while there are none, a batch that is not built or whose
 *      instance biases are not in the probes file, a lightmap page that is a shadow map and the other way around. Without the run
 *      time shader system (COgreRootSetup::StartShaderGenerator) nothing is applied.
 *    - Scene look: the scene user data "sceneLook" names the ".guplook.<codec>" file (the codec is the last extension) of the
 *      resource group; CSceneLook::Create() makes the look on the viewport of SetViewport(), after the baked lighting, and Update()
 *      advances it with the camera of that viewport. A scene without a viewport, a name prefix or a file that is no
 *      look is refused by name. The names a look refers to (the sun node, volumes) are those of the scene file.
 *    - Runtime virtual textures: a node with the user data "rvt" is the corner of a volume of a CRuntimeVirtualTexture: "<name>
 *      size=<x>,<y>,<z> [terrain=<node of a terrain>] [type=worldHeight|surface|worldHeight+surface] [levels=<n>] [resolution=<n>]
 *      [firstLevelSide=<metres>] [mips=<n>]". The node places the corner and the orientation of the volume, the size is in metres along its
 *      local axes. A "worldHeight" volume (the default) needs the terrain; a "surface" volume makes the camera centred clipmap
 *      (SSettings::virtualTextureLevels, virtualTextureResolution and virtualTextureMips without levels=, resolution= and mips=), which a render system with
 *      fewer than 2 multiple render targets refuses by name.
 *
 *  What a hook cannot do exactly is left out and listed by name in GetProblems() with the node or the file it concerns. Use from the
 *  thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneLoaderHooks
{
    public:

    enum ETerrainPath
    {
        TERRAINPATH_AUTO = 0    ,   /**< the Ogre terrain component when it is supported, else the mesh path; a terrain with holes by EHolePath */
        TERRAINPATH_OGRE        ,   /**< the Ogre terrain component when it is supported, whatever EHolePath says, else the mesh path */
        TERRAINPATH_MESH            /**< the mesh path */
    };

    enum EHolePath
    {
        HOLEPATH_SURFACE = 0    ,   /**< holes by discard in the surface of the Ogre path */
        HOLEPATH_MESH               /**< a terrain with hole pictures takes the mesh path */
    };

    /** The path a terrain is built with */
    enum EBuiltPath
    {
        BUILTPATH_OGRE = 0      ,
        BUILTPATH_MESH
    };

    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SSettings
    {
        public:

        ETerrainPath terrainPath;               /**< TERRAINPATH_AUTO */
        EHolePath holePath;                     /**< HOLEPATH_SURFACE */
        bool useGrass;                          /**< attach a CGrassField to terrains with grass; true */
        CGrassField::SSettings grass;
        CTerrainMeshBuilder::SOptions mesh;
        UInt32 virtualTextureLevels;            /**< levels of the clipmap of a surface volume without levels=; 4 */
        UInt32 virtualTextureResolution;        /**< texels of a clipmap level without resolution=; 1024 */
        UInt32 virtualTextureMips;              /**< mipmaps of a clipmap level without mips=, 1 for the full size only; CRuntimeVirtualTexture::DefaultMipCount */
        bool useBakedLighting;                  /**< apply the baked lighting of the scene; true */
        bool useLook;                           /**< make the scene look of the scene; true */

        SSettings( void );
    };

    /** The "rvt" user data of a node, parsed */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SVolumeSpec
    {
        public:

        CORE::CString name;
        Float32 size[ 3 ];                      /**< metres along the local axes of the node */
        CORE::CString terrainNode;              /**< the name of the node of the terrain of the world height; empty: none */
        bool hasWorldHeight;
        bool hasSurface;
        UInt32 levels;                          /**< 0: the setting of the hooks */
        UInt32 resolution;                      /**< 0: the setting of the hooks */
        Float32 firstLevelSide;                 /**< 0: the clipmap default */
        UInt32 mips;                            /**< 0: the setting of the hooks */

        SVolumeSpec( void );
    };

    CSceneLoaderHooks( void );

    ~CSceneLoaderHooks();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    /** The viewport the scene look is made on; NULL (the default): a scene look is refused by name. Before ApplyScene() */
    void SetViewport( Ogre::Viewport* viewport );

    /**
     *  The instance batches of the scene, which the application built (CInstanceBatchBuilder::BuildFromSceneNodes()) and which the baked
     *  lighting of batch bindings goes to. NULL (the default): ApplyScene() builds the batches that the nodes name and Clear() takes them out.
     *  Before ApplyScene()
     */
    void SetInstanceBatches( CInstanceBatchBuilder* batches );

    /**
     *  Before the decode of the scene "sceneName" of 'group': reads the instance expansion manifest next to it and prepares the groups
     *  and managers it names. False with a text in GetProblems() when there is a manifest that cannot be used; a scene without one
     *  gives true.
     */
    bool PrepareExpansion( Ogre::SceneManager& sceneManager, const CORE::CString& group, const CORE::CString& sceneName );

    /**
     *  After the decode, with the transforms of the nodes of 'root' up to date: the parameter collections, the wind, the light
     *  profiles, the chunks of the instance expansion, the level sequences, the baked lighting and the scene look.
     *  'namePrefix' is the prefix the decode gave the names of the scene.
     */
    void ApplyScene( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& sceneName,
                     const CORE::CString& namePrefix = CORE::CString::Empty );

    /** Whether a terrain has grass maps, detail layers or layers that link grass types: only such a terrain gets a CGrassField */
    static bool HasGrass( const CTerrainDefinition& definition );

    /** The path a terrain gets under the settings (see the class); 'isTerrainSupported' is CTerrainBuilder::IsSupported() */
    static EBuiltPath ChooseTerrainPath( const SSettings& settings, const CTerrainDefinition& definition, bool isTerrainSupported );

    /** The path ChooseTerrainPath() gives for the settings of the hooks and the terrain component of this build */
    EBuiltPath ChooseTerrainPath( const CTerrainDefinition& definition ) const;

    /**
     *  The mesh path of a terrain: builds the tiles below a node at 'origin' (the corner of the grid with the smallest column and
     *  row, as CTerrainBuilder::Build() places it; no rotation, no scale). 'nodeName' is the name of the node of the terrain in the scene.
     */
    bool BuildMeshTerrain( Ogre::SceneManager& sceneManager, const CORE::CString& nodeName, const Ogre::Vector3& origin, const CTerrainDefinition& definition,
                           const GUCEF::vector< UInt16 >& samples, const CORE::CString& group, CORE::CString& problem );

    /**
     *  A terrain that is built (by either path): attaches its grass and keeps what a world height volume needs of it. The terrain
     *  of 'nodeName' is the one a volume names with terrain=.
     */
    void RegisterTerrain( Ogre::SceneManager& sceneManager, const CORE::CString& nodeName, const Ogre::Vector3& origin, const CTerrainDefinition& definition,
                          const GUCEF::vector< UInt16 >& samples, const CORE::CString& group, EBuiltPath path );

    /** After the terrains: the runtime virtual texture volumes of the nodes of 'root' */
    void ApplyVolumes( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group );

    /** Every frame: pages the grass and sets the levels of detail of the mesh terrain for the camera, advances the clipmaps and the sequences that play */
    void Update( const Ogre::Camera& camera, Float32 deltaSeconds );

    /** The same without a camera: only the sequences advance */
    void Update( Float32 deltaSeconds );

    /** Takes everything the hooks made out of the scene and resets the wind they set; before the scene or its manager goes */
    void Clear( void );

    /** What the hooks left out or could not do, as text */
    const CORE::CString::StringVector& GetProblems( void ) const;

    /** The parameter collections the last ApplyScene() loaded */
    UInt32 GetParameterCollectionCount( void ) const;

    /** The number of lights that got a light profile */
    UInt32 GetBoundLightCount( void ) const;

    /** Whether the last ApplyScene() set the wind, and the node it took it from */
    bool HasWind( void ) const;
    const CORE::CString& GetWindNode( void ) const;

    /** The baked lighting the last ApplyScene() applied; NULL for none */
    const CBakedLightingBuilder* GetBakedLighting( void ) const;

    /** The resource name of the ".gupbake" file that was applied; empty for none */
    const CORE::CString& GetBakedLightingFile( void ) const;

    /** The number of bindings (nodes and instance batches) of the applied baked lighting */
    UInt32 GetBakedBindingCount( void ) const;

    /** The scene look the last ApplyScene() made; NULL for none */
    CSceneLook* GetLook( void ) const;

    /** The resource name of the ".guplook" file that was applied; empty for none */
    const CORE::CString& GetLookFile( void ) const;

    /** The expansion of the instance batches */
    const CInstanceExpansionLoader& GetExpansion( void ) const;

    /** The resource name of the manifest PrepareExpansion() found and used; empty for none */
    const CORE::CString& GetExpansionManifest( void ) const;

    UInt32 GetSequenceCount( void ) const;
    CLevelSequencePlayer* GetSequencePlayer( UInt32 index ) const;

    /** The terrains registered and the path each was built with */
    UInt32 GetTerrainCount( void ) const;
    bool GetTerrainPath( UInt32 index, EBuiltPath& path ) const;
    const CGrassField* GetGrassField( UInt32 index ) const;
    const CTerrainMeshBuilder* GetMeshTerrain( UInt32 index ) const;

    UInt32 GetVolumeCount( void ) const;
    CRuntimeVirtualTexture* GetVolume( UInt32 index ) const;

    /**
     *  The "rvt" user data of a node as text: a name, then key=value words (see the class). False with the reason in 'problem' for a
     *  text without a name, a size that is not three numbers above 0, an unknown key or type, or a number that is not one. Pure.
     */
    static bool ParseVolumeSpec( const CORE::CString& text, SVolumeSpec& spec, CORE::CString& problem );

    /** The resource name of the manifest of the scene "<folder>/<stem>.scene": "<folder>/<stem>.gupexp.<codec>"; empty when there is none in the group */
    static CORE::CString FindExpansionManifest( const CORE::CString& group, const CORE::CString& sceneName );

    /** The resource names of the ".gupmpc.<codec>" files in the folder of a scene */
    static void FindParameterCollections( const CORE::CString& group, const CORE::CString& sceneName, CORE::CString::StringVector& names );

    private:

    CSceneLoaderHooks( const CSceneLoaderHooks& src );              /**< not implemented */
    CSceneLoaderHooks& operator=( const CSceneLoaderHooks& src );   /**< not implemented */

    struct STerrain;
    struct SSequence;

    void LoadParameterCollections( const CORE::CString& group, const CORE::CString& sceneName );
    void ApplyWind( Ogre::SceneNode& root );
    void ApplyLightProfiles( Ogre::SceneNode& root, const CORE::CString& group );
    void LoadExpansionChunks( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix );
    void LoadSequences( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix );
    void ApplyBakedLighting( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix );
    void SelectBakedLighting( Ogre::SceneManager& sceneManager, const CORE::CString& file, const CORE::CString& group, const CORE::CString& namePrefix,
                              const MATERIAL::CBakedLightingData* data, MATERIAL::CBakedLightingDefinition& definition );
    void BuildInstanceBatches( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group );

    void ApplyLook( Ogre::SceneManager& sceneManager, Ogre::SceneNode& root, const CORE::CString& group, const CORE::CString& namePrefix );
    bool ReadSequence( const CORE::CString& resourceName, const CORE::CString& group, SFX::CLevelSequenceDefinition& definition, CORE::CString& problem );
    void CollectSubSequences( const SFX::CLevelSequenceDefinition& definition, const CORE::CString& group, UInt32 depth, SSequence& sequence );
    void LoadFoliage( const CTerrainDefinition& definition, const CORE::CString& group, CGrassField& field );
    STerrain* FindTerrain( const CORE::CString& nodeName ) const;
    void AddProblem( const CORE::CString& text );
    void ResetWind( void );

    private:

    typedef GUCEF::vector< STerrain* > TTerrainVector;
    typedef GUCEF::vector< SSequence* > TSequenceVector;
    typedef GUCEF::vector< CRuntimeVirtualTexture* > TVolumeVector;

    SSettings m_settings;
    CInstanceExpansionLoader m_expansion;
    CORE::CString m_expansionManifest;
    CORE::CString::StringVector m_problems;
    UInt32 m_collectionCount;
    UInt32 m_boundLights;
    bool m_hasWind;
    CORE::CString m_windNode;
    TTerrainVector m_terrains;
    TSequenceVector m_sequences;
    TVolumeVector m_volumes;
    CORE::CString::StringVector m_wantedTerrains;   /**< the nodes of the terrains that a volume names: they keep their heights */
    Ogre::Viewport* m_viewport;
    CInstanceBatchBuilder* m_batches;
    CInstanceBatchBuilder* m_ownBatches;                    /**< made by ApplyScene() without batches of the application */
    CBakedLightingBuilder* m_bakedLighting;
    CORE::CString m_bakedLightingFile;
    UInt32 m_bakedBindingCount;
    CSceneLook* m_look;
    CORE::CString m_lookFile;
    Ogre::SceneManager* m_sceneManager;
    CORE::CString m_sceneManagerName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOADERHOOKS_H ? */
