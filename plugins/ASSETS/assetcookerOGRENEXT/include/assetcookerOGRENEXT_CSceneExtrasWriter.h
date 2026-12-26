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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H
#include "assetcookerOGRENEXT_CSceneFormatWriter.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSCENEFORMATWRITER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#include "assetcookerOGRECOMMON_CRuntimeVirtualTexturePlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CRUNTIMEVIRTUALTEXTUREPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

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
 *  Writes what the SceneFormat of OgreNext cannot express about a scene, as a document of its own beside it
 *  (<stem>.scene.gucef.json), keyed by the node names of CSceneFormatWriter:
 *
 *    version      1
 *    nodes        per node with something to say:
 *      userData         the extras of the node and the properties of SetNodeProperty()
 *      prefabInstance   the prefab the node is an instance of
 *      prefabScene      the scene file of the other asset the node is an instance of
 *      skinNode         the node that holds the item of the skinned mesh of the node
 *      particleSystem   template, prewarm, startDelay, playOnAwake
 *      animations       the clips that animate the node and are not skeletal: name "<clip>/<node>", length, loop, keys (time,
 *                       position, rotation as w x y z, scale) relative to the transform of the node
 *      morph            the morph targets of the mesh of the node: targets (the names of the poses), weights (one per target, at
 *                       rest) and animations: the clips that animate them, with name "<clip>/<node>", length, loop and keys (time,
 *                       weights) that are played linearly
 *      lodMeshes        the levels of detail that are meshes of their own, from near to far: mesh, screenRelativeHeight, and
 *                       strategyValue, the value of the screen ratio pixel count strategy at which the level starts
 *      camera           the camera of the node, as the model holds it
 *      decal            the decal of the node, as the model holds it, with the datablock name of its material
 *    v1Meshes     the mesh files with morph targets, in the v1 format: the application loads them with v1::MeshManager and makes the
 *                 mesh of the items from them with MeshManager::createByImportingV1(), under the name that the scene file uses
 *    instanceBatches  the instances of prefab assets: prefabInstance, prefabScene and the names of their nodes, which have
 *                 no items
 *    sockets      the attachment points: name, node, translation, rotation (x y z w), scale
 *    environment  the environment of the asset, as the model holds it, and skyTextureFiles: the cooked sky texture
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CSceneExtrasWriter : public OGRECOMMON::CIScenePropertySink
{
    public:

    /** The scene must outlive the writer */
    CSceneExtrasWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** A text member of the user data of a node */
    void SetNodeProperty( UInt32 node, const CORE::CString& name, const CORE::CString& value );

    /** A property of the user data of a node that a shared cook step sets; the value is text */
    virtual void SetNodeProperty( UInt32 node, const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    /** The cooked light profile of a light: the property "lightProfile" of the nodes that have the light */
    virtual void SetLightProfile( UInt32 light, const CORE::CString& resourceName ) GUCEF_VIRTUAL_OVERRIDE;

    /** A property of the user data of the scene of the asset; the value is text */
    virtual void SetSceneProperty( const CORE::CString& type, const CORE::CString& name, const CORE::CString& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetAnimationPrefix( UInt32 clip, const CORE::CString& prefix ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetAnimationName( UInt32 clip, const CORE::CString& nodeName ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The runtime virtual texture volumes of the scene */
    void SetRuntimeVirtualTextureVolumes( const OGRECOMMON::CRuntimeVirtualTexturePlan::TVolumeVector& volumes );

    /** The particle system template of a node, with the values the template cannot hold */
    void SetParticleSystem( UInt32 node, const CORE::CString& templateName, Float32 prewarm, Float32 startDelay, bool playOnAwake );

    /**
     *  The morph targets of the mesh that a node shows.
     *  @param meshName the resource name of the mesh file
     *  @param names a name per target, that of its pose
     *  @param restWeights a weight per target
     */
    void SetMorphTargets( UInt32 node, const CORE::CString& meshName, const CORE::CString::StringVector& names, const GUCEF::vector< Float32 >& restWeights );

    /**
     *  The levels of detail of the mesh of a node that are meshes of their own (CLodLevel::GetManualMeshName())
     *  @param shadowLevel the finest level that casts shadows: 0 the mesh of the node, 1 the first of the levels
     */
    void SetLevelMeshes( UInt32 node, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias, UInt32 shadowLevel );

    /** The environment of the scene of the asset */
    void SetEnvironment( const ASSETCONVERTER::CAssetEnvironment& environment );

    /** The resource names of the cooked sky texture of the environment: one file, or the six faces of a cube in the order of GetCubeFaceNames() */
    void SetSkyTextureFiles( const CORE::CString::StringVector& files );

    /** The cameras as the sidecar keeps them; used when their number is that of the scene */
    void SetCameras( const GUCEF::vector< ASSETCONVERTER::CAssetCamera >& cameras );

    /** The sockets, whose nodes are those of the scene */
    void SetSockets( const ASSETCONVERTER::CAssetSocket::TSocketVector& sockets );

    /** The decals that CAssetNode::decal indexes, with what the arrays give those that are placed; 'arrays' must outlive the writer */
    void SetDecals( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CDecalArrayCook& arrays );

    /** The datablock names of the materials of the scene, for the decals */
    void SetMaterialNames( const CORE::CString::StringVector& materialNames );

    /** The scene files of other assets, below the resource path */
    void SetResourcePath( const CORE::CString& resourcePath );

    /**
     *  The document for the file that 'format' has written last. 'prefab' is the prefab of that file, NULL for none;
     *  'isScene' for the scene of the asset, which has its environment and sockets. False when there is nothing to say.
     */
    bool Write( const CSceneFormatWriter& format            ,
                const ASSETCONVERTER::CAssetPrefab* prefab  ,
                bool isScene                                ,
                CORE::CDataNode& document                   );

    private:

    void WriteNode( UInt32 node, const CSceneFormatWriter& format, const ASSETCONVERTER::CAssetPrefab* prefab, CORE::CDataNode& entry );

    void WriteMorphTargets( UInt32 node, const CORE::CString& nodeName, CORE::CDataNode& entry );

    void WriteAnimations( UInt32 node, const CORE::CString& nodeName, CORE::CDataNode& entry );

    CSceneExtrasWriter( const CSceneExtrasWriter& src );              /**< not implemented */
    CSceneExtrasWriter& operator=( const CSceneExtrasWriter& src );   /**< not implemented */

    private:

    class SParticles
    {
        public:

        CORE::CString templateName;
        Float32 prewarm;
        Float32 startDelay;
        bool playOnAwake;
    };

    class SMorphTargets
    {
        public:

        CORE::CString meshName;
        CORE::CString::StringVector names;
        GUCEF::vector< Float32 > restWeights;
    };

    class SLevelMeshes
    {
        public:

        OGRECOMMON::CLodTable::TLevelVector levels;
        Float32 lodBias;
        UInt32 shadowLevel;
    };

    typedef GUCEF::map< CORE::CString, CORE::CString > TPropertyMap;

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    GUCEF::map< UInt32, TPropertyMap > m_properties;
    TPropertyMap m_sceneProperties;
    TNameMap m_animationPrefixes;                   /**< by the index of the clip */
    OGRECOMMON::CRuntimeVirtualTexturePlan::TVolumeVector m_virtualTextureVolumes;
    GUCEF::map< UInt32, SParticles > m_particles;
    GUCEF::map< UInt32, SMorphTargets > m_morphTargets;
    GUCEF::map< UInt32, SLevelMeshes > m_levelMeshes;
    ASSETCONVERTER::CAssetEnvironment m_environment;
    CORE::CString::StringVector m_skyTextureFiles;
    GUCEF::vector< ASSETCONVERTER::CAssetCamera > m_cameras;
    ASSETCONVERTER::CAssetDecal::TDecalVector m_decals;
    const CDecalArrayCook* m_decalArrays;
    ASSETCONVERTER::CAssetSocket::TSocketVector m_sockets;
    CORE::CString::StringVector m_materialNames;
    CORE::CString m_resourcePath;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSCENEEXTRASWRITER_H ? */
