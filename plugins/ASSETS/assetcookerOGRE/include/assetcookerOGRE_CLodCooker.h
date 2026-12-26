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

#ifndef GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMesh.h"

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODGENERATORSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#include "assetcookerOGRECOMMON_CLodTable.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */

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
 *  Gives the cooked meshes of Ogre 1.x their levels of detail (OGRECOMMON::CLodTable holds the tables and the values), with
 *  Ogre's screen ratio pixel count strategy.
 *
 *  - Source LODs (policy "source"): the meshes of the other levels of a LOD group are cooked as meshes of their own and
 *    become manual levels.
 *  - Generated LODs (policy "generate"): MeshLodGenerator reduces the mesh by the reduction table of the policy, the
 *    "lod" rules of the manifest:
 *        "lod": { "policy": "generate", "method": "proportional",
 *                 "levels": [ { "screenRelativeHeight": 0.25, "reduction": 0.5 }, { "screenRelativeHeight": 0.1, "reduction": 0.8 } ] }
 *    "method" is "proportional" (the part of the vertices removed, 0 to 1; the default), "constant" (the number of
 *    vertices removed) or "collapseCost" (reduce until the cost exceeds the value). Without "levels" the table above
 *    is used. Meshes that are a level of a LOD group of the source keep their source levels.
 *  - LOD settings of the source asset (CLodSettingsFacts): the MinLod of the cook profile leaves out the levels of a LOD
 *    group in front of it, and when the pack gives no "levels" table the reduction of the LOD groups of the settings is
 *    the table of the policy "generate". The hysteresis per level goes into the "<mesh>.meshlod.json" document
 *    (CMeshLodDocument) that the CLodHysteresisListener of pluginglueOGRE reads.
 *  - Policy "auto" (the default): the authored levels of the source as "source"; the levels that the source generates
 *    itself (CAssetLodGroup::generated, the reduction settings of the source models) are made by GenerateFromSettings; a
 *    mesh that is made with continuous detail in the source (Nanite) or has no levels and more triangles than the setting
 *    "autoLodMinTriangles" (2000) gets a chain of generated levels (CLodTable::NaniteChain). The reduction is Ogre's
 *    MeshLodGenerator, which collapses edges by a quadric error cost; the levels only select triangles of the vertices of
 *    the mesh, so skin weights and morph targets of the vertices that stay are exact. The cost of a collapse
 *    looks at positions only: a triangle can get its corners in different islands of the texture, which CMeshCooker::FitLevels() corrects.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CLodCooker
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /**
     *  How much larger a strategy value is than that of the size of the mesh itself: Ogre measures with the sphere around the origin of a
     *  mesh, which for a mesh with its origin at its foot is up to twice as large as the sphere around its middle, by which the screen
     *  heights of the levels go. At least 1
     */
    static Float32 GetSizeFactor( const Ogre::Mesh& mesh );

    /** Gives the mesh the manual levels (after level 0, from near to far); the number of levels made */
    static UInt32 ApplyManualLevels( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds one manual level behind the levels the mesh has (generated or manual), as its last level. Its strategy value must be
     *  smaller than that of the level before: 'lastLevelHeight' is the screen relative height of that level (0 when the mesh has no
     *  levels). False, reported, when it is not smaller or the level cannot be set. The mesh of the level is not loaded.
     */
    static bool AppendManualLevel( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodLevel& level, Float32 lastLevelHeight, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /** The levels (in the order of the mesh, nearest first) that the levels of detail of the mesh come from: the entries of 'levels' whose strategy value the mesh holds */
    static void SelectAppliedLevels( const Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias, OGRECOMMON::CLodTable::TLevelVector& applied );

    /** The number of vertices and triangles of the mesh (level 0) */
    static void CountGeometry( const Ogre::MeshPtr& mesh, UInt32& vertices, UInt32& triangles );

    /**
     *  Generates the levels of a given table (the levels with a reduction); the number of levels made. Levels that do not have fewer vertices than the
     *  level before, and those that save less than the settings ask for, are left out
     */
    static UInt32 GenerateLevels( Ogre::MeshPtr& mesh, const OGRECOMMON::CLodTable::TLevelVector& levels, const CORE::CString& method, const OGRECOMMON::CLodGeneratorSettings& settings, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Generates the levels that a source generates itself (CLodReductionPlan). The mesh is level 0 (lodIndex 0). The height of
     *  a level is its stated height; when none is stated, it is CLodTable::UnrealAutoScreenSize of the measured deviation of the
     *  level from level 0 with the pixel error of the level.
     *  @param unitsToCentimetres the number of centimetres in one unit of the mesh
     *  @param levels receives the table of the levels that were planned (the heights, the reductions that were applied)
     *  @return the number of levels of the mesh behind level 0
     */
    static UInt32 GenerateFromSettings( Ogre::MeshPtr& mesh, const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, const OGRECOMMON::CLodGeneratorSettings& settings, Float32 unitsToCentimetres, Float32 lodBias, OGRECOMMON::CLodTable::TLevelVector& levels, ASSETCONVERTER::CConversionReport& report );

    /** The number of vertices that the triangles of a level use and the number of triangles of the level (level 0 is the mesh itself) */
    static void CountLevel( const Ogre::MeshPtr& mesh, UInt32 lod, UInt32& vertices, UInt32& triangles );

    /** The indices of the whole triangles of a level of a submesh (level 0 is the submesh itself); false when it has none */
    static bool ReadLevelIndices( const Ogre::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, TUInt32Vector& indices );

    /**
     *  Gives the mesh levels whose triangles are known, in the place of those it has.
     *  @param values the strategy values of the levels, falling
     *  @param levels per submesh the triangles of every level
     *  @return false, reported, when the levels are not of the mesh or cannot be set
     */
    static bool SetLevels( Ogre::Mesh& mesh, const GUCEF::vector< Float32 >& values, const GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels, ASSETCONVERTER::CConversionReport& report );

    /** Gives a level of a submesh these triangles, in a buffer of its own with indices as wide as the number of vertices asks for */
    static void WriteLevelIndices( Ogre::Mesh& mesh, UInt32 subMeshIndex, UInt32 level, const TUInt32Vector& indices );

    /**
     *  Orders the triangles of the generated levels of a submesh for the vertex cache (ASSETCONVERTER::CIndexOrderOptimiser); the vertices keep the
     *  order of the first level
     */
    static void OrderLevels( Ogre::Mesh& mesh, UInt32 subMeshIndex );

    /**
     *  Leaves out the first levels of a mesh with generated levels: the level at 'count' is its full detail then, and the vertices that no
     *  level uses any more are gone, with their bone assignments and pose offsets. A mesh keeps its last level, and fewer are left out when a
     *  submesh would have no triangles. A mesh with manual levels or shared vertices stays as it is.
     *  @return the number of levels that were left out
     */
    static UInt32 DropFirstLevels( Ogre::Mesh& mesh, UInt32 count );

    private:

    /** Takes the vertices that no level uses out of a submesh and numbers the others in the order of their first use */
    static void CompactVertices( Ogre::Mesh& mesh, UInt32 subMeshIndex );

    CLodCooker( void );
    ~CLodCooker();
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

#endif /* GUCEF_ASSETCOOKER_OGRE_CLODCOOKER_H ? */
