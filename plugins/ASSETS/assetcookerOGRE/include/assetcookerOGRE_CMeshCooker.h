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

#ifndef GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"
#include "OgreSkeleton.h"
#include "OgreMaterial.h"

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  Builds an Ogre v1 mesh from a mesh of the intermediate and writes it as .mesh (MeshSerializer, the newest version
 *  of 14.6.3, little endian).
 *
 *  - Submeshes per material: submeshes of the intermediate with the same material and the same vertex streams are
 *    merged into one; each submesh has vertex data of its own, laid out by Ogre's auto-organised declaration for its
 *    animation (skeletal, poses with or without normals), and 16 bit indices up to 65535 vertices, else 32 bit.
 *  - Streams: position, normal, tangent (four components, the handedness in w), vertex colour (8 bits per channel) and
 *    up to four UV sets. Where the material of a submesh uses a normal map and the submesh has no tangents, tangents are
 *    generated per triangle from the normal map's UV set (reported: not MikkTSpace).
 *  - Skinning: a mesh whose vertices have at most four influences goes through Ogre (the weights are listed per vertex, a source with
 *    padded zero weights is compacted). A submesh that uses more bones than a submesh of Ogre can address (256: its blend indices have
 *    8 bits) is split by bone subsets (CBoneSubsetSplitter), so a rig of any size works. The mesh links to the skeleton given; the bone
 *    of a weight is the index of its joint in the skin.
 *    A mesh with a vertex of 5 to 16 influences is never reduced: it takes the GUCEF skinning of pluginglueOGRE (CGucefSkinningSubRenderState). Every
 *    submesh then holds all influences of every vertex, normalised, as global bone handles (the joint index) in four groups of at most four: the first
 *    in the blend elements, the others in texture coordinate sets (CSkinningLayout), without bone assignments and without a split by bone
 *    subsets (the palette texture holds up to 1024 bones). The materials of its submeshes are variants '<material>/skinned=...' with the line
 *    'gucef_skinning' (CMaterialScriptWriter::AddSkinnedMaterial). Refused by name: a vertex with more than 16 influences, a joint or skeleton beyond
 *    1024 bones, too few free texture coordinate sets for the influences, morph targets, hidden face sets or a submesh without weights next to skinned ones.
 *  - Morph targets become poses (one per target and submesh, offsets and, where the target has them, normal offsets)
 *    and every clip that animates the weights of a node that uses the mesh becomes a pose animation of the length of
 *    the clip, with keys at the key times of the weights (CWeightChannelSampler adds those that step and cubic spline keys need).
 *    Weights at rest other than 0 (node weights or default weights) are added to the rest shape when no clip animates them and
 *    the nodes that use the mesh agree; otherwise they are reported: Ogre has no base weights.
 *  - Bounds: the box and sphere of the positions, with the morph offsets added.
 *
 *  Submeshes get their material by name: a material of that name that does not exist yet is made empty in the
 *  resource group of the cooker for the time of the cooking, as Ogre needs one to name it.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CMeshCooker
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** How a submesh is skinned: 'influences' 0 for the skinning of Ogre (4 at most), else the GUCEF skinning with that many influences per vertex */
    struct SSkinningPlan
    {
        UInt32 influences;              /**< the most influences of a vertex of the submesh, 0 when Ogre skins it */
        TUInt32Vector sets;             /**< the texture coordinate sets of the groups after the first (indices, weights per group) */
        bool normals;                   /**< the vertices have normals, which are skinned */
        bool tangents;                  /**< the vertices have tangents (given or made), which are skinned */
        SSkinningPlan( void );
    };
    typedef GUCEF::vector< SSkinningPlan > TSkinningPlanVector;

    CMeshCooker( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    ~CMeshCooker();

    /**
     *  Builds the mesh under the resource name in the resource group of the cooker.
     *
     *  @param materialNames the Ogre material name of every material of the scene, by index
     *  @param defaultMaterialName the material of submeshes without one
     *  @param skinIndex the skin of the mesh, -1 for none
     *  @param skeleton the skeleton of that skin, linked to the mesh
     *  @param animatedNodes the nodes that use the mesh, whose weight channels become its pose animations
     */
    bool Build( UInt32 meshIndex                                ,
                const CORE::CString& resourceName               ,
                const CORE::CString::StringVector& materialNames,
                const CORE::CString& defaultMaterialName        ,
                Int32 skinIndex                                 ,
                const Ogre::SkeletonPtr& skeleton               ,
                const TUInt32Vector& animatedNodes              );

    /**
     *  The buffer manager the mesh makes its vertex and index buffers with (not owned; it must outlive the mesh), before Build(). NULL,
     *  the default, is that of the render system. A cook into a file sets a software one: the mesh is only written, so its buffers need
     *  no GPU, and a cook on a thread of a pool has no context of the render system to make GPU buffers in
     */
    void SetBufferManager( Ogre::HardwareBufferManagerBase* bufferManager );

    Ogre::MeshPtr& GetMesh( void );

    bool Save( const CORE::CString& vfsPath ) const;

    /** Takes the mesh and the materials made for it out of their managers */
    void Destroy( void );

    /** The names of the materials Build() made because the resource group of the cooker had none of that name */
    void GetMadeMaterials( CORE::CString::StringVector& names ) const;

    /** Lets go of the mesh and the materials made for it without taking them out of their managers: their new owner removes them (an in-memory build) */
    void Keep( void );

    /**
     *  The Ogre material of the triangles of a submesh that hidden face sets hide (CAssetSubMesh::hiddenBy): a variant of the
     *  material of the submesh, '<material>/hiddenBy=<set>+<set>'. The material script decides what it shows: nothing while one of
     *  the sets is active, the material of the submesh otherwise. The base name is the part before "/hiddenBy=".
     */
    static CORE::CString GetHiddenFaceMaterialName( const CORE::CString& baseMaterialName, const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy );

    /**
     *  The name of an Ogre submesh whose triangles hidden face sets hide: 'hiddenBy=<set>+<set>#<index>' (index: of the submesh in
     *  the mesh, for unique names). An application that switches outfits hides such a submesh with SubEntity::setVisible() while
     *  one of the named sets is active, and gives it the base material when none is.
     */
    static CORE::CString GetHiddenFaceSubMeshName( const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy, UInt32 index );

    /** Merges the submeshes of the mesh that have the same material, the same hidden face sets and the same streams; the number merged away */
    static UInt32 MergeSubMeshesByMaterial( const ASSETCONVERTER::CAssetMesh& mesh, ASSETCONVERTER::CAssetMesh& merged );

    /** What the reduction of the influences of the vertices of a submesh to the four that Ogre keeps cost */
    struct SInfluenceReduction
    {
        UInt32 reducedVertices;         /**< the vertices that had more than four influences */
        UInt32 mostInfluences;          /**< the most influences one vertex had */
        Float64 lostWeightSum;          /**< the sum, over the reduced vertices, of the part of the weight that the dropped influences had */
        Float32 lostWeightMax;          /**< the biggest such part of one vertex */
        SInfluenceReduction( void );
    };

    /**
     *  Keeps the four strongest influences of every vertex of the submesh and renormalises them to a sum of one; the
     *  influences of the submesh become four per vertex at most. The weight that the dropped influences had is added
     *  to 'reduction' (the approximation: a vertex with more influences moves a little differently than in the source).
     */
    static void ReduceInfluences( ASSETCONVERTER::CAssetSubMesh& subMesh, SInfluenceReduction& reduction );

    /**
     *  How each submesh of the (merged) mesh is skinned: with more than 4 influences on a vertex somewhere in the mesh every submesh takes the GUCEF
     *  skinning, else none ('influences' 0). False with the reason in 'problem' when the mesh cannot be cooked (see the class description).
     *
     *  @param skeletonBones the bones of the skeleton the mesh will link to
     */
    static bool PlanSkinning( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& merged, UInt32 skeletonBones, TSkinningPlanVector& plans, CORE::CString& problem );

    /** The material of a submesh with the GUCEF skinning: '<material>/skinned=<influences>x<uv sets>[n][t]' (normals, tangents) */
    static CORE::CString GetSkinnedMaterialName( const CORE::CString& baseMaterialName, const SSkinningPlan& plan, UInt32 uvSets );

    /** The arguments of the 'gucef_skinning' line of the material script: influences, sets, normals, tangents */
    static CORE::CString GetSkinningScript( const SSkinningPlan& plan );

    /** Tangents (x, y, z, handedness) per vertex from positions, normals and a UV set; false without them */
    static bool GenerateTangents( ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 uvSet );

    private:

    bool BuildSubMesh( const ASSETCONVERTER::CAssetSubMesh& source, UInt32 index, const CORE::CString& materialName, bool skinned, const SSkinningPlan& plan, Ogre::AxisAlignedBox& bounds );

    /**
     *  Adds the shape of the rest weights (those of the nodes that use the mesh, else the default weights of the targets) to the
     *  positions and normals, when no clip animates the weights and the users agree. True when the rest weights are not 0 and
     *  could not be baked: the mesh then rests at weight 0
     */
    bool BakeRestWeights( ASSETCONVERTER::CAssetMesh& mesh, const TUInt32Vector& animatedNodes );

    void BuildPoses( const ASSETCONVERTER::CAssetMesh& mesh, const TUInt32Vector& animatedNodes, bool restWeightsUnbaked );

    void UseMaterial( Ogre::SubMesh* subMesh, const CORE::CString& materialName );

    CMeshCooker( const CMeshCooker& src );              /**< not implemented */
    CMeshCooker& operator=( const CMeshCooker& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    Ogre::MeshPtr m_mesh;
    Ogre::HardwareBufferManagerBase* m_bufferManager;
    GUCEF::vector< Ogre::MaterialPtr > m_madeMaterials;
    CORE::CString m_name;
    SInfluenceReduction m_reduction;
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

#endif /* GUCEF_ASSETCOOKER_OGRE_CMESHCOOKER_H ? */
