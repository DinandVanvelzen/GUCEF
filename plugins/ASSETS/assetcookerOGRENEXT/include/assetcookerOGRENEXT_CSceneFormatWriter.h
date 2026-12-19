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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H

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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H
#include "assetcookerOGRENEXT_CDecalArrayCook.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CDECALARRAYCOOK_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the SceneFormat files of OgreNext (version 1, readable floats) of the node tree of an asset or of one of its prefabs,
 *  which OgreNext::SceneFormatImporter reads.
 *
 *  - The first scene node is the root of the scene that the importer imports into, every other node hangs below it or below
 *    another node, with its local position, rotation and scale. Names are those of the intermediate, made unique within the
 *    file. The levels of a LOD group after the first are left out.
 *  - A node with a mesh gets an item of the same name. A skinned mesh is drawn in the space of the scene, so its item is on a
 *    node of its own ("<node>.skin") below the root, placed at the space of the scene relative to the root of the file.
 *  - The meshes have the datablock names of their materials: an item names datablocks only for the material overrides of a
 *    prefab instance.
 *  - A node with a light gets a light. The intensity is the power scale: candela and lux as they are, the values of a
 *    relative environment times pi (the Lambert term of the PBS is 1/pi). Point and spot lights fall off by the inverse
 *    square of the distance: the PBS divides by 0.5 plus the quadratic term times the square of the distance, so the
 *    quadratic term and the power scale are both multiplied by a factor that puts the 0.5 within a centimetre of the
 *    light. A light without a range reaches as far as its light counts, which keeps it out of the light lists of the rest of
 *    the scene. Rect lights are area lights with linearly transformed cosines.
 *  - The ambient light of an environment is the ambient light of the scene.
 *  - A decal that CDecalArrayCook placed gets a decal on a node of its own ("<node>.decal") below its node: the box is the scale of
 *    that node, which projects along its Y axis. The array textures of the decals are those of the scene.
 *  - What SceneFormat has no member for (node clips, particle systems, user data, cameras, sockets, the environment, the
 *    surface and the fades of decals)
 *    is written by CSceneExtrasWriter under the node names of this writer.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CSceneFormatWriter
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::map< UInt32, CORE::CString > TNameMap;

    /** Many copies of one mesh below a node, as an instance batch of the intermediate has them */
    class CInstances
    {
        public:

        CInstances( void ) : node( 0 ), castShadows( true ), renderingDistance( 0.0f ) {}

        UInt32 node;                                /**< the node the transforms are relative to */
        CORE::CString namePrefix;                   /**< an instance is named by it with its index */
        CORE::CString meshName;                     /**< empty: nodes without items, the instances of a prefab */
        CORE::CString::StringVector datablocks;     /**< a datablock per submesh, empty text for the material of the mesh */
        CORE::CString prefabAsset;                  /**< the prefab asset the instances show, empty for a mesh */
        CORE::CString prefabScene;                  /**< its scene file */
        bool castShadows;
        Float32 renderingDistance;                  /**< 0: no limit */
        GUCEF::vector< Float32 > transforms;        /**< per instance: translation xyz, rotation xyzw, scale xyz */
    };
    typedef GUCEF::vector< CInstances > TInstancesVector;

    /** The scene must outlive the writer */
    CSceneFormatWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The cooked mesh of a node */
    void SetItem( UInt32 node, const CORE::CString& meshName, bool skinned );

    /** A node to leave out, with its subtree */
    void Exclude( UInt32 node );

    /** A node to leave out of the scene of the asset (Write() with a 'spaceRoot' of -1), with its subtree; the files of prefabs keep it */
    void ExcludeFromScene( UInt32 node );

    /** The environment of the asset: its lighting units and ambient light */
    void SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment );

    /** The lights as the sidecar keeps them (rect lights, which glTF cannot hold); used when their number is that of the scene */
    void SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights );

    /**
     *  Nodes that are instances of another asset get an item of the single mesh of that asset. 'notMeshAssets' are the paths of
     *  assets known to be no mesh.
     */
    void SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets );

    /** The datablock names of the materials of the scene, for the overrides */
    void SetMaterialNames( const CORE::CString::StringVector& materialNames );

    /** The decals that CAssetNode::decal indexes, with what the arrays give them; 'arrays' must outlive the writer */
    void SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CDecalArrayCook& arrays );

    /** Every instance becomes a node below the node of the batch, with an item when there is a mesh */
    void AddInstances( const CInstances& instances );

    /**
     *  The instances of prefabs that the last Write() made nodes for: what CInstances said about them, with the names of the
     *  nodes in 'nodeNames', one list per entry of 'batches'
     */
    void GetPrefabInstances( TInstancesVector& batches, GUCEF::vector< CORE::CString::StringVector >& nodeNames ) const;

    /**
     *  The SceneFormat text of the subtrees of the roots. 'prefab' gives the overrides of its instances, NULL for none.
     *  'spaceRoot' is the node whose parent space is the space of the file, -1 for the scene.
     */
    CORE::CString Write( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot );

    /** The mesh resource names the last Write() referenced, each once */
    const CORE::CString::StringVector& GetReferences( void ) const;

    /** The name every node of the last Write() got */
    const TNameMap& GetNodeNames( void ) const;

    /** The name of the node that holds the item of a skinned mesh of a node, as the last Write() made it; empty for none */
    CORE::CString GetSkinNodeName( UInt32 node ) const;

    /** The name of the decal of a node, and of the node below it that holds the decal, as the last Write() made it; empty for none */
    CORE::CString GetDecalName( UInt32 node ) const;

    /** The path of the other asset that a node shows as a single mesh, empty for none */
    CORE::CString GetReferencedMeshAsset( UInt32 node ) const;

    /** A number as SceneFormat takes it: the importer reads a number without a decimal point or exponent as no float */
    static CORE::CString FormatFloat( Float32 value );

    private:

    void WriteNode( UInt32 node, UInt32 parentIndex );

    UInt32 AddSceneNode( const CORE::CString& name, UInt32 parentIndex, const MATH::TFloat32Transform3D& transform );

    void WriteItem( UInt32 node, UInt32 sceneNode, const CORE::CString& meshName );

    void WriteInstances( UInt32 node, UInt32 sceneNode );

    void WriteLight( UInt32 node, UInt32 sceneNode );

    void WriteDecal( UInt32 node, UInt32 sceneNode );

    /** The members of "scene" */
    CORE::CString SceneSettingsText( void ) const;

    CORE::CString GetName( UInt32 node );

    /** 'members' is text of further members, each with a comma before it */
    CORE::CString MovableObjectText( const CORE::CString& name, UInt32 sceneNode, UInt32 node, const CORE::CString& members = CORE::CString::Empty ) const;

    void AddReference( const CORE::CString& meshName );

    CSceneFormatWriter( const CSceneFormatWriter& src );              /**< not implemented */
    CSceneFormatWriter& operator=( const CSceneFormatWriter& src );   /**< not implemented */

    private:

    class SItem
    {
        public:

        CORE::CString mesh;
        bool skinned;
    };
    typedef GUCEF::map< UInt32, SItem > TItemMap;

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TItemMap m_itemMeshes;
    GUCEF::set< UInt32 > m_excluded;
    GUCEF::set< UInt32 > m_sceneExcluded;
    ASSETCONVERTER::CAssetEnvironment m_environment;
    bool m_hasEnvironment;
    GUCEF::vector< ASSETCONVERTER::CAssetLight > m_lights;
    bool m_referencedMeshes;
    CORE::CString m_resourcePath;
    CORE::CString::StringVector m_notMeshAssets;
    CORE::CString::StringVector m_materialNames;
    const ASSETCONVERTER::CAssetPrefab* m_prefab;
    bool m_writingScene;
    CORE::CString::StringVector m_sceneNodes;       /**< the entries of "scene_nodes" */
    CORE::CString::StringVector m_items;            /**< the entries of "items" */
    CORE::CString::StringVector m_lightEntries;     /**< the entries of "lights" */
    CORE::CString::StringVector m_decalEntries;     /**< the entries of "decals" */
    CORE::CString::StringVector m_references;
    TNameMap m_names;
    TNameMap m_skinNodeNames;
    TNameMap m_decalNames;
    ASSETCONVERTER::CAssetDecal::TDecalVector m_decals;
    const CDecalArrayCook* m_decalArrays;
    GUCEF::map< UInt32, UInt32 > m_sceneNodeOfNode;
    CORE::CString::StringSet m_usedNames;
    TInstancesVector m_instances;
    GUCEF::vector< size_t > m_prefabInstanceBatches;                /**< the entries of m_instances with a prefab that the last Write() made */
    GUCEF::vector< CORE::CString::StringVector > m_prefabInstanceNodes;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H ? */
