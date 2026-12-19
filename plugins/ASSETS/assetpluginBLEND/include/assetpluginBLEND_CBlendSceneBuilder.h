/*
 *  assetpluginBLEND: The scene of a Blender file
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H
#include "assetpluginBLEND_CBlendMetaballMesher.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMETABALLMESHER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#include "assetpluginBLEND_CBlendFile.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#include "assetpluginBLEND_CBlendPathResolver.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#include "assetpluginBLEND_CBlendImageReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDIMAGEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H
#include "assetpluginBLEND_CBlendMaterialReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H
#include "assetpluginBLEND_CBlendMeshReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H
#include "assetpluginBLEND_CBlendArmatureReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDARMATUREREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H
#include "assetpluginBLEND_CBlendActionReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDACTIONREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H
#include "assetpluginBLEND_CBlendModifierStack.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERSTACK_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#include "assetpluginBLEND_CBlendModifierEnvironment.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMODIFIERENVIRONMENT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#include "assetpluginBLEND_CBlendVertexGroups.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDVERTEXGROUPS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H
#include "assetpluginBLEND_CBlendLightCameraReader.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDLIGHTCAMERAREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H
#include "assetpluginBLEND_CBlendPointInstancer.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDPOINTINSTANCER_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds the model of a .blend file: the first scene of the file with its units and axes, and the objects that are
 *  exported with their meshes, materials and images.
 *
 *  The exported objects are those that a render of the scene shows: objects of the collections below the scene
 *  collection that the first view layer does not exclude and that are not hidden in renders, whose own render
 *  restriction is off, and that are not used as the shape of a bone (a bone shape is a helper). The parents of
 *  exported objects are exported as nodes without content so that the hierarchy stays.
 *
 *  Objects, meshes and materials that the file links from another .blend file are read from that file, which is
 *  looked up through the path of the library; it becomes a dependency of the asset. Light and camera objects become a light
 *  or camera on a child node of the node of the object. An empty that instances a collection gets the objects of the collection
 *  below it as nodes of their own (the meshes are shared). Curve objects are evaluated by CBlendCurveReader (the splines go to the node extras "curve", a curve with bevel,
 *  extrude or bevel object also gets a mesh). A metaball object that is the basis of its family gets the surface of the metaballs of the family as its mesh (CBlendMetaballMesher). Object types that are not read yet (text and so on) become
 *  nodes without content and are named in the report. The modifiers of a mesh are evaluated by CBlendModifierStack; the
 *  modifiers that it cannot evaluate are reported and the mesh is exported without them.
 *
 *  An armature object becomes a node with the bones below it as nodes; a mesh that an armature deforms (an armature modifier
 *  or an armature parent) gets the vertex group weights of the deform bones and a skin, and its shape keys become morph
 *  targets. The actions of the objects, their NLA strips and the actions of the file that name the bones and shape keys of
 *  the scene become animation clips.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendSceneBuilder : public CBlendModifierEnvironment
{
    public:

    CBlendSceneBuilder( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& context, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    virtual ~CBlendSceneBuilder();

    bool Build( void );

    /** The facts about the scene that the modifiers need (CBlendModifierEnvironment) */
    virtual CBlendStructView ResolveObject( const CBlendStructView& pointer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetObjectMatrix( const CBlendStructView& object, MATH::TFloat32Matrix4D& matrix ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetCurvePaths( const CBlendStructView& curveObject, TPathVector& paths ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetImagePath( const CBlendStructView& image, CORE::CString& vfsPath ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetVertexGroupWeight( const CBlendStructView& object, const CORE::CString& group, UInt32 subMesh, UInt32 vertex, Float32& weight ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Int32 GetFlippedJoint( const CBlendStructView& object, UInt32 joint ) GUCEF_VIRTUAL_OVERRIDE;

    /** The name of the child of the settings of the asset that holds the settings of the importer: "blend" */
    static const char* GetSettingsName( void );

    private:

    CBlendSceneBuilder( const CBlendSceneBuilder& src );                /**< not implemented */
    CBlendSceneBuilder& operator=( const CBlendSceneBuilder& src );     /**< not implemented */

    typedef GUCEF::vector< CBlendFile* > TFileVector;
    typedef GUCEF::map< UInt64, Int32 > TKeyMap;
    typedef GUCEF::map< CORE::CString, Int32 > TNameMap;

    UInt64 KeyOf( const CBlendStructView& view ) const;
    CBlendFile* LoadLibrary( const CBlendStructView& library );
    CBlendStructView ResolveLinked( const CBlendStructView& view );
    void ReadFacts( const CBlendFile& file, const CBlendStructView& blendScene );
    void CollectObjects( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects );
    void CollectFromCollection( const CBlendStructView& collection, CBlendStructView::TViewVector& objects, TKeyMap& seen );
    void CollectFromScene( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects, TKeyMap& seen );
    void CollectFromBaseList( const CBlendStructView& blendScene, CBlendStructView::TViewVector& objects, TKeyMap& seen );
    void CollectFromLayerCollection( const CBlendStructView& layerCollection, CBlendStructView::TViewVector& objects, TKeyMap& seen );
    void FindBoneShapes( TKeyMap& shapes );
    Int32 AddObject( const CBlendStructView& object, bool isContentExported );
    Int32 AddMesh( const CBlendStructView& object, const CBlendStructView& meshData, Int32 armature );
    void AssignMesh( const CBlendStructView& object, UInt32 node, const CBlendStructView& meshData );
    void ReadSlotMaterials( const CBlendStructView& object, const CBlendStructView& data, GUCEF::vector< Int32 >& slotMaterials );
    void AddCurve( const CBlendStructView& object, UInt32 node, const CORE::CString& name );

    /** A text object: the mesh of the text, with the modifiers of the object evaluated */
    void AddText( const CBlendStructView& object, UInt32 node, const CORE::CString& name );
    void AddMetaball( const CBlendStructView& object, UInt32 node, const CORE::CString& name );
    MATH::TFloat32Matrix4D GetWorldMatrix( const CBlendStructView& object );
    Int32 FindArmature( const CBlendStructView& object );
    void AddPendingSkins( void );
    /** Instances of the children of a mesh at its vertices or faces; true when the object instances them */
    bool AddPointInstances( const CBlendStructView& object, UInt32 node, const CBlendStructView& meshData );
    /** Whether the object is a child that its parent mesh instances at its vertices or faces: it has no place of its own */
    bool IsInstanceChild( const CBlendStructView& object );
    /** Reports what the instancing of the object does that is not converted, and the bits that the table of the generation does not know */
    void ReportInstancing( const CBlendStructView& object, const CORE::CString& name );
    void ReportContent( const CBlendStructView& object, const CORE::CString& name );
    void ReadSettings( void );
    bool IsHidden( const CBlendStructView& object ) const;
    void AddObjectContent( const CBlendStructView& object, UInt32 node, const CORE::CString& name );
    void ExpandCollectionInstance( const CBlendStructView& object, UInt32 node, UInt32 depth );
    void CollectInstanceObjects( const CBlendStructView& collection, CBlendStructView::TViewVector& objects, TKeyMap& seen, UInt32 depth );
    Int32 AddInstanceMember( const CBlendStructView& object, UInt32 rootNode, UInt32 depth, const TKeyMap& members, TKeyMap& created );

    private:

    CORE::CString m_vfsPath;
    ASSETCONVERTER::CAssetPackContext& m_context;
    ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CBlendPathResolver* m_resolver;
    CBlendImageReader* m_images;
    CBlendMaterialReader* m_materials;
    TFileVector m_files;                    /**< the .blend file and the libraries it links */
    CORE::CString::StringVector m_filePaths;
    TKeyMap m_nodes;                        /**< object -> node */
    TKeyMap m_boneShapes;
    TNameMap m_meshes;                      /**< mesh data and the materials of its slots -> mesh */
    TKeyMap m_readMeshes;                   /**< mesh data -> index in m_slotMeshes */
    GUCEF::vector< ASSETCONVERTER::CAssetMesh > m_slotMeshes;
    GUCEF::vector< UInt8 > m_slotMeshOk;
    GUCEF::vector< GUCEF::vector< CBlendMeshReader::TUInt32Vector > > m_slotSourceVertices;
    GUCEF::vector< CBlendMeshEditor::TFaceMaps > m_slotFaces;           /**< per slot mesh: the Blender face of every triangle */
    CBlendStructView::TViewVector m_sceneObjects;   /**< the objects of the scene that are exported */
    TKeyMap m_prefabCollections;                    /**< the collections that have a prefab */
    GUCEF::vector< CBlendMeshTopology > m_slotTopologies;                  /**< per slot mesh: the vertices and faces of the Blender mesh */
    CBlendInstanceFlags* m_instanceFlags;
    bool m_isInstanceTableReported;
    CBlendModifierStack* m_modifiers;
    CBlendLightCameraReader* m_lightsCameras;
    bool m_exportHiddenObjects;
    UInt32 m_unevaluatedModifiers;
    CBlendArmatureReader* m_armatures;
    CBlendActionReader* m_actions;
    Float32 m_frameRate;
    GUCEF::vector< UInt32 > m_skinNodes;            /**< the mesh nodes that get a skin once all nodes exist */
    GUCEF::vector< Int32 > m_skinArmatures;
    Int32 m_evalSlot;                               /**< the mesh slot (m_slotMeshes) whose modifiers are evaluated; -1 for a mesh that was made by the evaluation (curve, text) */
    Int32 m_evalArmature;                           /**< the armature (m_armatures) that deforms the mesh being evaluated; -1 for none */
    CBlendVertexGroups m_evalGroups;                /**< the vertex groups of the mesh being evaluated */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSCENEBUILDER_H ? */
