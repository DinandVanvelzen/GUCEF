/*
 *  assetpluginUNREAL: Converts the assets that the actors of a level refer to once per level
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H
#include "assetpluginUNREAL_CUnrealSkeletalMesh.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H
#include "assetpluginUNREAL_CUnrealStaticMesh.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "gucefCORE_CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The assets that the actors of one level refer to, converted once per level and shared by the actors: mesh slot names and default
 *  materials, scene materials, particle system templates and Blueprint templates. A template is a subtree below the templates root
 *  of the scene that Place() clones (CAssetScene::CloneSubtree) below the node of an actor.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSceneAssetCache
{
    public:

    CUnrealSceneAssetCache( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& textureFolder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );
    ~CUnrealSceneAssetCache();

    /** The slot names and default materials (object paths) of a static mesh: the tagged StaticMaterials of the mesh package, read once; false when the package is not in the pack or holds no mesh */
    bool GetMeshSlots( const CORE::CString& meshPath, CORE::CString::StringVector& slotNames, CORE::CString::StringVector& defaultMaterials );

    /** The bounds of a static mesh (ExtendedBounds: origin and box extent in cm) from its package, read once with the slots; false when the package is not in the pack or holds no mesh or no bounds */
    bool GetMeshBounds( const CORE::CString& meshPath, Float64 boundsOrigin[ 3 ], Float64 boundsExtent[ 3 ] );

    /**
     *  The level material names of the OverrideMaterials of a component: one per slot of the mesh (at least one per override), the name of
     *  the scene material of an override, empty for a slot that keeps its material. 'overridesBeyondSlots' is set when the component
     *  overrides more slots than the mesh has (or the mesh is not readable)
     */
    void GetOverrideMaterialNames( const CORE::CString& meshPath, bool meshResolved, const CORE::CString::StringVector& overrides, CORE::CString::StringVector& names, bool& overridesBeyondSlots );

    /** The scene material index of a material (instance) object path, converted once per path, -1 when it cannot be converted */
    Int32 GetMaterial( const CORE::CString& materialPath );

    /**
     *  The template root node of a particle system object path (Cascade when 'cascade', else Niagara): the system converted once per
     *  path below the templates root, with its sound emitters (the Niagara emitters with PlayAudio). -1 when the system is not in the pack
     *  or cannot be converted (the report says why)
     */
    Int32 GetParticleTemplate( const CORE::CString& systemPath, bool cascade );

    /** The index in scene.audioEffects of the audio effect of a sound object path (SoundWave, SoundCue, MetaSoundSource), converted once per path; -1 when it cannot be converted */
    Int32 GetAudioEffect( const CORE::CString& soundPath );

    /**
     *  Converts the skeletal mesh of an object path below the parent node: bones, skin and meshes with their materials, sockets and
     *  physics asset colliders. Every call makes its own nodes and skin; the mesh data is read once per path (up to a limit of paths).
     *  'overrideMaterials' are object paths per slot (an empty one keeps the material of the slot). 'meshRoot' receives the node of the mesh.
     *  False when the mesh is not in the pack or cannot be converted (the report says why)
     */
    bool PlaceSkeletalMesh( const CORE::CString& meshPath, const CORE::CString::StringVector& overrideMaterials, UInt32 parentNode, UInt32& meshRoot );

    /** A component of a Blueprint template as the converter of the Blueprint made it */
    struct SBlueprintComponent
    {
        CORE::CString name;                 /**< the variable name of the component */
        CORE::CString className;
        CORE::CString ownerClass;           /**< the generated class of the Blueprint that defines the component */
        Int32 parentIndex;                  /**< in the components of the template, -1 for a component below the root of the Blueprint */
        Int32 templateExport;               /**< in the package of the Blueprint that defines the component, -1 when there is none */
        CORE::CDataNode properties;         /**< the tagged properties of the component template with the overrides of the child Blueprints */
        UInt32 node;                        /**< the node of the component in the template */
        UInt32 orderIndex;                  /**< the position of the node in the depth first order of the template: the node of a clone is the new root plus this */
        CORE::CString meshPath;             /**< the StaticMesh of the component, empty when it names none */
        CORE::CString meshVfsPath;          /**< the VFS path of the package of the mesh, empty when it is not in the pack */
        bool instanced;                     /**< an (hierarchical) instanced static mesh component: its instances are kept below, not as a batch */
        bool hasInstanceData;               /**< the template holds the instances of the component */
        UInt32 customDataFloats;
        GUCEF::vector< Float32 > transforms;    /**< the instances, ten floats each (translation, rotation, scale) */
        SBlueprintComponent( void );
    };

    typedef GUCEF::vector< SBlueprintComponent > TBlueprintComponentVector;

    /** A Blueprint converted once */
    class SBlueprintTemplate
    {
        public:

        Int32 root;                         /**< the template root node, -1 when the Blueprint could not be converted */
        CORE::CString assetPath;            /**< the VFS path of the package of the Blueprint, the object path when the package is not in the pack */
        CORE::CString problem;              /**< why there is no template */
        TBlueprintComponentVector components;
        SBlueprintTemplate( void );
    };

    /**
     *  The template root node of a Blueprint class object path (the Blueprint asset is the path without the suffix _C): the Blueprint read
     *  and converted once with its meshes as referenced mesh nodes (prefabInstance = the VFS path of the mesh package) and its instanced mesh
     *  components kept as data, below the templates root. -1 when the Blueprint is not in the pack or cannot be converted (the report says
     *  why, GetBlueprintInfo() holds the reason)
     */
    Int32 GetBlueprintTemplate( const CORE::CString& classPath );

    /** The template data of a class path that GetBlueprintTemplate() was asked for, NULL when it was not */
    const SBlueprintTemplate* GetBlueprintInfo( const CORE::CString& classPath ) const;

    /**
     *  Clones the template subtree below the parent node; 'newRoot' is the node of the clone. The sound emitters of the template
     *  (at a node of the subtree, or with a particle system of the subtree) are copied for the clone
     */
    bool Place( UInt32 templateRoot, UInt32 parentNode, UInt32& newRoot );

    /** The node below which the templates live, created on first use */
    UInt32 GetTemplatesRoot( void );

    /**
     *  The template root node of a static mesh with its mesh data in this scene (the mesh of the asset, not a reference to the asset): the
     *  mesh converted once per path, with its colliders, below the templates root. -1 when the mesh is not in the pack or cannot be converted
     *  (the report says why). 'Place' clones it
     */
    Int32 GetEmbeddedMesh( const CORE::CString& meshPath );

    /**
     *  The embedded mesh template of GetEmbeddedMesh() registered once as a prefab of the scene (CAssetScene::prefabs, rooted at the template
     *  root), named after the mesh and unique among the prefab names; the cooker writes a scene file per prefab. 'prefabName' receives the
     *  name. The template root, -1 when the mesh cannot be embedded
     */
    Int32 GetEmbeddedMeshPrefab( const CORE::CString& meshPath, CORE::CString& prefabName );

    /**
     *  The template root node of a spline mesh: the embedded mesh with every level of detail deformed along the spline of 'params' (the
     *  deformation the engine computes in its vertex shader), the material overrides per slot applied (an empty path keeps the slot), the
     *  convex and triangle mesh colliders of the mesh deformed with it. One template per mesh, parameters and overrides. -1 when the mesh
     *  cannot be embedded or has no extent along the spline axis. The box, sphere and capsule shapes of the mesh are not carried over:
     *  the engine builds the collision of a spline mesh from convex and triangle meshes only
     */
    Int32 GetSplineMesh( const CORE::CString& meshPath, const CUnrealSplineMeshParams& params, const CORE::CString::StringVector& overrideMaterials );

    /** The number of spline mesh templates made, their vertices (all levels) and the vertices of the meshes they were made from */
    UInt32 GetSplineTemplateCount( void ) const;
    UInt64 GetSplineBakedVertexCount( void ) const;
    UInt64 GetSplineSourceVertexCount( void ) const;
    /** The number of times the embedded mesh of a path was read from its package */
    UInt32 GetEmbeddedMeshReadCount( void ) const;

    private:

    friend class CBlueprintPlacer;

    class SMeshSlots
    {
        public:

        bool valid;
        CORE::CString::StringVector slotNames;
        CORE::CString::StringVector defaultMaterials;
        bool hasBounds;
        Float64 boundsOrigin[ 3 ];
        Float64 boundsExtent[ 3 ];

        SMeshSlots( void );
    };

    typedef GUCEF::map< CORE::CString, SMeshSlots > TMeshSlotMap;
    typedef GUCEF::map< CORE::CString, Int32 > TMaterialMap;
    typedef GUCEF::map< CORE::CString, Int32 > TTemplateMap;

    /** A skeletal mesh read once: the data, the export in its package and the scene material per slot */
    class SSkeletalEntry
    {
        public:

        bool valid;
        UInt32 exportIndex;
        CUnrealSkeletalMesh mesh;
        GUCEF::vector< Int32 > slotMaterials;

        SSkeletalEntry( void );
    };

    typedef GUCEF::map< CORE::CString, SSkeletalEntry* > TSkeletalMeshMap;

    /** A static mesh embedded once: the data, the material per slot and the template it made */
    struct SEmbeddedEntry
    {
        bool valid;
        Int32 root;                         /**< the template root, -1 when it could not be made */
        CORE::CString prefabName;           /**< the name of the prefab that was registered for the template, empty when none */
        UInt32 firstMesh;                   /**< the index in scene.meshes of the first level of detail */
        CUnrealStaticMesh mesh;
        GUCEF::vector< Int32 > slotMaterials;
        SEmbeddedEntry( void ) : valid( false ), root( -1 ), firstMesh( 0 ), mesh(), slotMaterials() {}
    };
    typedef GUCEF::map< CORE::CString, SEmbeddedEntry* > TEmbeddedMap;
    typedef GUCEF::map< CORE::CString, Int32 > TSplineMap;
    static const size_t MaxCachedSkeletalMeshes = 16;

    CUnrealSceneAssetCache( const CUnrealSceneAssetCache& src );
    CUnrealSceneAssetCache& operator=( const CUnrealSceneAssetCache& src );

    bool ReadMeshSlots( const CORE::CString& meshPath, SMeshSlots& slots );
    Int32 ConvertParticleSystem( const CORE::CString& systemPath, bool cascade );
    bool ReadSkeletalMesh( const CORE::CString& meshPath, CUnrealPackage& package, SSkeletalEntry& entry );
    Int32 ConvertBlueprint( const CORE::CString& classPath, SBlueprintTemplate& info );
    bool ResolveMeshPackage( const CORE::CString& meshPath, CORE::CString& vfsPath );

    private:
    const CUnrealObjectPathResolver* m_resolver;
    CIUnrealOodleProvider* m_provider;
    CORE::CString m_textureFolder;
    ASSETCONVERTER::CAssetScene* m_scene;
    ASSETCONVERTER::CConversionReport* m_report;
    Int32 m_templatesRoot;
    TMeshSlotMap m_meshSlots;
    TMaterialMap m_materials;
    TTemplateMap m_particleTemplates;
    TMaterialMap m_audioEffects;
    TSkeletalMeshMap m_skeletalMeshes;
    typedef GUCEF::map< CORE::CString, SBlueprintTemplate* > TBlueprintMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TPathTextMap;
    TBlueprintMap m_blueprints;
    TPathTextMap m_meshPackages;
    TEmbeddedMap m_embedded;
    TSplineMap m_splineMeshes;
    UInt32 m_embeddedReads;
    UInt64 m_splineBakedVertices;
    UInt64 m_splineSourceVertices;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */
