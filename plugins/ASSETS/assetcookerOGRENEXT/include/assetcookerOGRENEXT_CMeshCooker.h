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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"
#include "OgreMesh2.h"

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#include "pluginglueOGRECOMMON_OgreV1Names.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H
#include "AssetConverterLib_CInfluenceReduction.h"
#define ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H
#endif /* ASSETCONVERTERLIB_CINFLUENCEREDUCTION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#include "assetcookerOGRENEXT_CMaterialPlanTable.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLANTABLE_H ? */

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

class CAuthoredLodMesh;

/*-------------------------------------------------------------------------*/

/**
 *  Cooks a mesh of the intermediate to a v2 mesh of OgreNext, the format its render queue draws without a conversion at load, and
 *  writes it as .mesh with the v2 MeshSerializer.
 *
 *  - Submeshes of one material are merged. The triangles that hidden face sets hide are submeshes of their own with a material
 *    variant (OGRECOMMON::CHiddenFaceNames).
 *  - The UV sets are those of the plan of the material (CMaterialPlan). A lit submesh without normals gets those of its faces, one
 *    with a normal map gets tangents when the source has none.
 *  - A vertex keeps its four strongest bone weights, what the skinning of OgreNext reads. A submesh with more than 255 bones is
 *    split by bone subsets, so a skeleton of any size works.
 *  - Vertices that are equal are one, and triangles and vertices are in an order that the vertex cache of the hardware likes
 *    (ASSETCONVERTER::CIndexOrderOptimiser), those of the levels of detail too. Triangles of blended materials keep their order.
 *  - The elements of a vertex have small types (CVertexPacker), except in a mesh with morph targets.
 *  - Levels of detail are index buffers of the mesh: generated ones (CLodCooker), or the authored meshes of the levels, whose
 *    vertices become part of the mesh (CAuthoredLodMesh).
 *  - Triangles of generated levels that lie over seams of the texture coordinates are fitted to one island each, with a few vertices more
 *    for them (ASSETCONVERTER::CLevelTextureFitter).
 *  - Weights of morph targets at rest are added to the shape when no clip animates them. A mesh with morph targets is written with
 *    the v1 MeshSerializer, as the v2 mesh file has no place for poses: the application imports it with
 *    MeshManager::createByImportingV1(), which makes the poses that the HLMS blends on the graphics card. The weights over time are
 *    not in the file (CSceneExtrasWriter). A submesh has 16 morph targets at most, the most that the HLMS blends.
 *
 *  Needs a prepared COgreNextCookEnvironment, whose buffer managers the mesh uses: no graphics call is made. The work on the
 *  managers of OgreNext is done under the line lock.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CMeshCooker
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** All of them must outlive the cooker */
    CMeshCooker( const COgreNextCookEnvironment& environment      ,
                 const ASSETCONVERTER::CAssetScene& scene         ,
                 const CMaterialPlanTable& materialPlans          ,
                 ASSETCONVERTER::CConversionReport& report        );

    ~CMeshCooker();

    /**
     *  Takes 'optimiseIndices' and 'packVertices' of the profile. A cooker that is not told a profile does neither: the vertices and
     *  triangles of the mesh are those of the source, in its order and precision
     */
    void SetProfile( const ASSETCONVERTER::CCookProfile& profile );

    /** How the levels of the next build are generated */
    void SetGeneratorSettings( const OGRECOMMON::CLodGeneratorSettings& settings );

    /** The next build generates the levels of a reduction table (CLodCooker::GenerateLevels()) */
    void SetReductionTable( const OGRECOMMON::CLodTable::TLevelVector& levels, const CORE::CString& method, Float32 lodBias );

    /** The next build generates the levels that the source describes (CLodCooker::GenerateFromSettings()) */
    void SetGeneratedLevels( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 lodBias );

    /**
     *  The levels in front of 'level' that the builds generate are left out, the full detail with them: the mesh has the vertices that the
     *  levels from there on use. At least the last level stays. 0, the default, keeps them all
     */
    void SetStartLevel( UInt32 level );

    /** The number of generated levels that the last build left out in front */
    UInt32 GetDroppedLevelCount( void ) const;

    /**
     *  The next build takes meshes of the scene as the levels of the mesh, one per entry of 'levels' (its height). When they cannot
     *  be levels of one mesh the mesh is built without them: GetLevelProblem()
     */
    void SetAuthoredLevels( const TUInt32Vector& meshes, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias );

    /**
     *  The next build makes a mesh to draw and not to write: a v2 mesh, also with morph targets, whose buffers are of the manager
     *  of the render system. Called with the render system current (COgreNextRenderContextScope), as is the build
     */
    void SetRuntimeVaoManager( Ogre::VaoManager* vaoManager );

    /**
     *  Builds the mesh under the resource name in the resource group of the cooker.
     *
     *  @param materialNames the datablock name of every material of the scene, by index
     *  @param defaultMaterialName the datablock of submeshes without a material
     *  @param skeleton the skeleton the mesh is skinned to (CSkeletonCooker); null for a mesh that is not skinned
     *  @param nodes the nodes that use the mesh, whose weight channels tell whether morph targets are animated
     */
    bool Build( UInt32 meshIndex                                                    ,
                const CORE::CString& resourceName                                   ,
                const CORE::CString::StringVector& materialNames                    ,
                const CORE::CString& defaultMaterialName                            ,
                const PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr& skeleton      ,
                const TUInt32Vector& nodes                                          );

    /** Null when there is none, and for a mesh with morph targets to write */
    const Ogre::MeshPtr& GetMesh( void ) const;

    /** The value of the LOD strategy from which the mesh shows its last level, 0 for a mesh without levels */
    Float32 GetLastLevelValue( void ) const;

    /** The mesh with morph targets to write; null for others */
    const Ogre::v1::MeshPtr& GetV1Mesh( void ) const;

    /** The number of levels of detail behind the first */
    UInt32 GetLevelCount( void ) const;

    /** Why the authored levels are not in the mesh; empty when they are or when there are none */
    const CORE::CString& GetLevelProblem( void ) const;

    /** A name per morph target of the mesh, that of its pose; empty for a mesh without */
    const CORE::CString::StringVector& GetMorphTargetNames( void ) const;

    /** Whether the shape of the mesh has the weights of the morph targets at rest in it */
    bool HasBakedRestWeights( void ) const;

    bool Save( const CORE::CString& vfsPath ) const;

    /** Takes the mesh out of the mesh manager */
    void Destroy( void );

    /** Leaves the mesh in the mesh manager: Destroy() and the destructor do not take it out */
    void Keep( void );

    private:

    enum ELevels
    {
        LEVELS_NONE = 0,
        LEVELS_TABLE,
        LEVELS_GENERATED,
        LEVELS_AUTHORED
    };
    typedef enum ELevels TLevels;

    typedef GUCEF::vector< TUInt32Vector > TUInt32VectorVector;

    /** The submeshes as the v1 mesh takes them; whether the weights at rest are in the shape */
    bool PrepareMesh( UInt32 meshIndex, bool skinned, const TUInt32Vector& nodes, ASSETCONVERTER::CAssetMesh& mesh );

    /** Skin weights to what a submesh of OgreNext takes */
    void PrepareSkinning( const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh );

    /** The streams that the datablock of the submesh reads, and what it cannot read */
    void PrepareStreams( const CORE::CString& meshName, ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 index, bool canRenumber );

    /** Adds the authored levels to the mesh; false, with m_levelProblem set, when they cannot be in one mesh */
    bool AddAuthoredLevels( bool skinned, const TUInt32Vector& nodes, CAuthoredLodMesh& mesh );

    /** The morph targets per submesh that become poses */
    void SelectMorphTargets( const ASSETCONVERTER::CAssetMesh& mesh, const TUInt32Vector& nodes, TUInt32VectorVector& selected );

    /** The submeshes with what the levels of the mesh from 'level' on use, and the levels behind that one per submesh; false when 'level' cannot be the first */
    static bool KeepLevelsFrom( const ASSETCONVERTER::CAssetMesh& source, const Ogre::v1::Mesh& mesh, UInt32 level, ASSETCONVERTER::CAssetMesh& reduced, GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels );

    /**
     *  Gives the triangles of the generated levels of the mesh corners that belong together in the texture (ASSETCONVERTER::CLevelTextureFitter).
     *  False when they have them already; else 'fitted' has the submeshes with the added vertices, and 'levels' the levels per submesh
     */
    bool FitLevels( const ASSETCONVERTER::CAssetMesh& source, const Ogre::v1::Mesh& mesh, ASSETCONVERTER::CAssetMesh& fitted, GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels );

    /** Builds a mesh again under its name, with these levels in the place of the generated ones behind the levels up to 'level' */
    bool RebuildV1Mesh( const ASSETCONVERTER::CAssetMesh& source                                ,
                        const GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels           ,
                        UInt32 level                                                            ,
                        const TUInt32VectorVector& morphTargets                                 ,
                        const CORE::CString::StringVector& materialNames                        ,
                        const CORE::CString& defaultMaterialName                                ,
                        bool skinned                                                            );

    /** Whether the simplifier makes the generated levels (OGRECOMMON::CSimplifiedLevels), not the mesh LOD generator */
    bool UsesSimplifier( void ) const;

    /** Builds the mesh with the levels that the simplifier makes; 'simplifiedMesh' receives the source with the vertices of the levels */
    bool BuildSimplified( const ASSETCONVERTER::CAssetMesh& source             ,
                          const TUInt32VectorVector& morphTargets              ,
                          const CORE::CString::StringVector& materialNames     ,
                          const CORE::CString& defaultMaterialName             ,
                          bool skinned                                         ,
                          ASSETCONVERTER::CAssetMesh& simplifiedMesh           );

    /** Orders the triangles of the generated levels for the vertex cache when the profile asks for it; those of blended materials keep their order */
    void OrderLevels( const ASSETCONVERTER::CAssetMesh& source, const TUInt32Vector& cookedSubMeshes, Ogre::v1::Mesh& mesh ) const;

    /** 'authored' is null for a mesh without authored levels, else 'source' is its mesh */
    bool BuildV1Mesh( const ASSETCONVERTER::CAssetMesh& source              ,
                      const CAuthoredLodMesh* authored                      ,
                      const GUCEF::vector< Float32 >* levelValues           ,
                      const TUInt32VectorVector& morphTargets               ,
                      const CORE::CString::StringVector& materialNames      ,
                      const CORE::CString& defaultMaterialName              ,
                      bool skinned                                          ,
                      Ogre::v1::MeshPtr& mesh                               );

    CMeshCooker( const CMeshCooker& src );              /**< not implemented */
    CMeshCooker& operator=( const CMeshCooker& src );   /**< not implemented */

    private:

    const COgreNextCookEnvironment& m_environment;
    const ASSETCONVERTER::CAssetScene& m_scene;
    const CMaterialPlanTable& m_materialPlans;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_name;
    Ogre::MeshPtr m_mesh;
    Ogre::v1::MeshPtr m_v1Mesh;                                             /**< a mesh with morph targets */
    Ogre::VaoManager* m_runtimeVaoManager;                                  /**< null for a mesh to write */
    TLevels m_levels;
    OGRECOMMON::CLodTable::TLevelVector m_levelTable;
    CORE::CString m_reductionMethod;
    OGRECOMMON::CLodGeneratorSettings m_generatorSettings;
    ASSETCONVERTER::CAssetLodGroup::TGeneratedVector m_generatedLevels;
    TUInt32Vector m_levelMeshes;                                            /**< per entry of m_levelTable */
    Float32 m_lodBias;
    UInt32 m_startLevel;
    UInt32 m_droppedLevels;
    UInt32 m_levelCount;
    CORE::CString m_levelProblem;
    CORE::CString::StringVector m_morphTargetNames;
    bool m_restWeightsBaked;
    bool m_optimisesIndices;
    bool m_packsVertices;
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

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */
