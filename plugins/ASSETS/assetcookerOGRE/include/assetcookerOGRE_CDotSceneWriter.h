/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H
#define GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes DotScene files (format version 1.1, as OgrePlugin_DotScene of 14.6.3 reads them) of the node tree of an
 *  asset or of one of its prefabs.
 *
 *  - Every node becomes a <node> with its local position, rotation and scale; names are those of the intermediate,
 *    made unique within the file (Ogre needs unique scene node names; the loader's "namePrefix" option keeps several
 *    loaded files apart). The levels of a LOD group after the first are left out: they are manual levels of the mesh.
 *  - A node with a mesh gets an <entity> of the same name with the cooked mesh. A skinned mesh is drawn in the space of
 *    the scene, as glTF skins are, so its entity is on a node of its own ("<node>.skin") at the top of the file, placed
 *    at the space of the scene relative to the root of the file.
 *  - A node with a light gets a <light>: glTF directional, point and spot lights with colour, the intensity as power
 *    scale, range and inverse square attenuation, and the spot cone (glTF gives half angles, Ogre full angles). The
 *    lighting units of the environment (SetEnvironment()) choose the power scale and the attenuation: "physical"
 *    (candela, lux) writes the intensity as it is and a constant attenuation term of 0.0001 (the clamp of 1 cm of the
 *    inverse square law), "relative" writes pi times the intensity (the Lambert term of the runtime shaders is 1/pi, the
 *    sources of relative scenes have none) and the same constant term; without lighting units the intensity is written
 *    as it is with a constant term of 1.
 *  - The <light> of a light with a light profile (SetLightProfile()) gets the <userData> property "lightProfile", the resource
 *    name of the .gupies file, which the Ogre DotScene loader stores in the user object bindings of the light.
 *  - A node with a decal (a decal of SetDecals() indexed by the node) gets the <userData> properties decalMaterial, decalSize,
 *    decalOffset, decalUv, decalSortOrder, decalOpacity, decalFade, decalAngleFade, decalAffects, decalLayerMask and
 *    decalAffectsTransparency that CDecalBuilder reads.
 *  - A node with a particle system gets a <particleSystem> of the same name with the template of the cooked particle
 *    script; the prewarm time, the start delay and whether the system plays from the start, which Ogre's scripts
 *    cannot hold, become <userData> properties "particlePrewarm", "particleStartDelay" and "particlePlayOnAwake".
 *  - Material overrides of prefab instances ("materials" in the overrides: material names of the scene, one per
 *    submesh) become the entity's "material" when there is one, else a user data property "materials".
 *  - The extras of a node (plain values) and the prefab it is an instance of (the node's reference, else the source
 *    prefab of an instance of the prefab written) become <userData> properties.
 *  - A node with a camera gets a <camera> of the name of the node: the vertical field of view for the aspect of the camera
 *    (16:9 for a camera that does not constrain it), the projection, the clipping distances (a far clip of 0 becomes 100000 metres
 *    like the light range) and the values the element cannot hold (horizontal field of view, physical values, orthographic width)
 *    as <userData> properties.
 *  - The clips that animate nodes that are not joints become <animations> of those nodes, named
 *    "<clip>/<node>", with keys relative to the written transform, as Ogre's node tracks are. The clips that SetAnimationPrefix()
 *    names get the prefix: "<prefix>/<clip>/<node>".
 *  - Text that SetNodeChildXml() gives for a node is written after its children, inside its <node>; the properties that
 *    SetSceneProperty() gives are <userData> properties of the scene element of the scene file.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CDotSceneWriter : public OGRECOMMON::CIScenePropertySink
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    CDotSceneWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** The cooked mesh of a node */
    void SetEntity( UInt32 node, const CORE::CString& meshName, bool skinned );

    /** A text property of the entity of a node (a <userData> property of the entity element); after SetEntity() */
    void SetEntityProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value );

    /** A property of a node (a <userData> property of the node element, after the extras of the node); 'type' is the DotScene property type ("str", "int", "float", "bool") */
    virtual void SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    /** The particle system template of a node, with the values the template cannot hold */
    void SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake );

    /** A node to leave out, with its subtree */
    void Exclude( UInt32 node );

    /** A node to leave out of the scene of the asset (Write() with a 'spaceRoot' of -1), with its subtree; the files of prefabs keep it */
    void ExcludeFromScene( UInt32 node );

    /** Whether the node, with its subtree, is not in the scene of the asset: Exclude() or ExcludeFromScene() */
    bool IsLeftOutOfScene( UInt32 node ) const;

    /**
     *  The mesh that the entity of a node shows, when the entity is nothing but a mesh at the node: not skinned, without properties of
     *  its own, and with no property set on its node (SetNodeProperty()). False otherwise and for a node without an entity
     */
    bool GetPlainEntity( UInt32 node, CORE::CString& mesh ) const;

    /** The scene of the asset gets no entity for the node: an instance batch draws it. The files of prefabs keep it */
    void SetDrawnInBatch( UInt32 node );

    /** Adds a node below 'parent' that names a batch of an instance batch file, to be drawn as entities where it cannot be drawn as instances. For the scene of the asset only */
    void AddBatchNode( UInt32 parent, const CORE::CString& name, const CORE::CString& file, UInt32 batch );

    /**
     *  The environment of the scene of the asset, written as <environment> and scene user data; 'skyTextureName' is the
     *  resource name of the cooked sky texture, empty for none. Nothing is written for an empty environment.
     */
    void SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment, const CORE::CString& skyTextureName );

    /**
     *  The decals that CAssetNode::decal indexes (the decals of the sidecar when the scene has none of its own); the material
     *  of a decal is named with the names of SetMaterialNames().
     */
    void SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals );

    /** The lights as the sidecar keeps them (rect lights and source sizes, which glTF cannot hold); used when their number is that of the scene */
    void SetLights( const GUCEF::vector< ASSETCONVERTER::CAssetLight >& lights );

    /**
     *  The resource name of the light profile (.gupies file) of a light of the scene (an index in the lights of the scene): the
     *  <light> elements of the nodes that use the light get the <userData> property "lightProfile", and the name is a reference
     *  of the file written.
     */
    virtual void SetLightProfile( UInt32 light, const CORE::CString& resourceName ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Nodes that are instances of another asset (a 'prefabInstance' that is no prefab of this asset and no node mesh) get an
     *  <entity> of the single mesh of that asset and the user data property "prefabScene". 'notMeshAssets' are the paths of
     *  assets known to be no mesh (nested prefabs): they get neither.
     */
    void SetReferencedMeshes( const CORE::CString& resourcePath, const CORE::CString::StringVector& notMeshAssets );

    /** The Ogre material names of the materials of the scene, for the overrides */
    void SetMaterialNames( const CORE::CString::StringVector& materialNames );

    /** The cameras as the sidecar keeps them (the physical values and extras glTF cannot hold); used when their number is that of the scene */
    void SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras );

    /**
     *  A property of the scene element (a <userData> property, after those of the environment); 'type' is the DotScene property type.
     *  Written by Write() for the scene of the asset only (a 'spaceRoot' of -1), not for prefab files.
     */
    virtual void SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  DotScene text that becomes part of a node: written after its children, before its closing tag. 'xml' holds whole lines
     *  (any depth relative to the node, "\n" separated, no indentation for the node itself); it is indented to the depth of the
     *  node and added to what the node has already. The text is not checked.
     */
    void SetNodeChildXml( UInt32 node, const CORE::CString& xml );

    /** The animations of a clip (an index in the animations of the scene) are written as "<prefix>/<clip>/<node>" */
    virtual void SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix ) GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the animation of a clip of the scene on a node, with the prefix that SetAnimationPrefix() gave it */
    virtual CORE::CString GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the animation of a clip on a node: "<clip>/<node name>", with "<prefix>/" in front when 'prefix' is not empty; a clip without a name is "clip<index>" */
    static CORE::CString MakeAnimationName( const CORE::CString& prefix, const ASSETCONVERTER::CAssetAnimation& clip, UInt32 clipIndex, const CORE::CString& nodeName );

    /**
     *  The names the nodes of a Write() with the same arguments get, found without keeping the text: for output that has to name
     *  nodes of the file before the file is written. Call it after the last setting that excludes nodes; the next Write() makes the same names.
     */
    const TNameMap& PreviewNodeNames( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot );

    /**
     *  The DotScene text of the subtrees of the roots. 'prefab' gives the overrides of its instances, NULL for none.
     *  'spaceRoot' is the node whose parent space is the space of the file, -1 for the scene.
     */
    CORE::CString Write( const TUInt32Vector& roots, const ASSETCONVERTER::CAssetPrefab* prefab, Int32 spaceRoot );

    /** The mesh resource names the last Write() referenced, each once */
    const CORE::CString::StringVector& GetReferences( void ) const;

    /** The name every node of the last Write() got */
    const TNameMap& GetNodeNames( void ) const;

    static CORE::CString Escape( const CORE::CString& text );

    private:

    void WriteNode( UInt32 node, UInt32 depth );

    void WriteTransform( const MATH::TFloat32Transform3D& transform, UInt32 depth, bool always );

    void WriteLight( UInt32 node, UInt32 depth );

    void WriteCamera( UInt32 node, UInt32 depth );

    /** The <property> elements of the decal of a node; none for a node without a decal */
    void GetDecalProperties( UInt32 node, CORE::CString::StringVector& lines ) const;

    void WriteEnvironment( UInt32 depth, CORE::CString::StringVector& userData );

    void WriteSceneUserData( UInt32 depth, const CORE::CString::StringVector& environmentLines );

    /** The asset path of the other asset the node shows as a single mesh; empty for none */
    CORE::CString GetReferencedMeshAsset( UInt32 node ) const;

    /** The entity attributes " castShadows" and " visible" from the extras of the node */
    CORE::CString GetEntityFlags( UInt32 node ) const;

    void WriteUserData( UInt32 node, UInt32 depth );

    void WriteParticleSystem( UInt32 node, UInt32 depth );

    void WriteAnimations( UInt32 node, UInt32 depth );

    void Line( UInt32 depth, const CORE::CString& text );

    CORE::CString GetName( UInt32 node );

    void AddReference( const CORE::CString& meshName );

    struct SEntity
    {
        CORE::CString mesh;
        bool skinned;
        CORE::CString::StringVector properties;     /**< <property> elements of the user data of the entity */
    };
    typedef GUCEF::map< UInt32, SEntity > TEntityMap;

    class SParticles
    {
        public:

        CORE::CString templateName;
        Float32 prewarm;
        Float32 startDelay;
        bool playOnAwake;

        SParticles( void )
            : templateName()
            , prewarm( 0.0f )
            , startDelay( 0.0f )
            , playOnAwake( false )
        {}
    };
    typedef GUCEF::map< UInt32, SParticles > TParticleMap;

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    TEntityMap m_entities;
    TParticleMap m_particles;
    GUCEF::map< UInt32, CORE::CString::StringVector > m_nodeProperties;     /**< <property> elements per node, see SetNodeProperty() */
    GUCEF::map< UInt32, CORE::CString > m_nodeChildXml;                     /**< text per node, see SetNodeChildXml() */
    CORE::CString::StringVector m_sceneProperties;                          /**< <property> elements of the scene, see SetSceneProperty() */
    GUCEF::map< UInt32, CORE::CString > m_animationPrefixes;                /**< see SetAnimationPrefix() */
    GUCEF::vector< ASSETCONVERTER::CAssetCamera > m_cameras;
    bool m_isPreview;
    GUCEF::set< UInt32 > m_excluded;
    GUCEF::set< UInt32 > m_sceneExcluded;
    GUCEF::set< UInt32 > m_drawnInBatch;                                    /**< see SetDrawnInBatch() */
    GUCEF::map< UInt32, CORE::CString::StringVector > m_batchNodes;         /**< the lines of the nodes of AddBatchNode() per parent */
    bool m_hasEnvironment;
    ASSETCONVERTER::CAssetEnvironment m_environment;
    CORE::CString m_skyTextureName;
    GUCEF::vector< ASSETCONVERTER::CAssetLight > m_lights;
    GUCEF::map< UInt32, CORE::CString > m_lightProfiles;                    /**< resource name per light, see SetLightProfile() */
    ASSETCONVERTER::CAssetDecal::TDecalVector m_decals;
    bool m_referencedMeshes;
    CORE::CString m_resourcePath;
    CORE::CString::StringVector m_notMeshAssets;
    bool m_writingScene;
    CORE::CString::StringVector m_materialNames;
    const ASSETCONVERTER::CAssetPrefab* m_prefab;
    CORE::CDynamicBuffer m_text;        /**< the document so far: it grows by many small pieces */
    CORE::CString::StringVector m_references;
    TNameMap m_names;
    CORE::CString::StringSet m_usedNames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CDOTSCENEWRITER_H ? */
