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

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLODGROUP_H
#include "AssetConverterLib_CAssetLodGroup.h"
#define ASSETCONVERTERLIB_CASSETLODGROUP_H
#endif /* ASSETCONVERTERLIB_CASSETLODGROUP_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  The levels of detail of the cooked meshes, with Ogre's screen ratio pixel count strategy
 *  ("screen_ratio_pixel_count"): the value of a level is the part of the viewport that the bounding sphere of the
 *  object covers when it switches to that level.
 *
 *  A screen relative height h (the height of the object relative to the height of the screen, as LOD groups and the
 *  screen coverage of MSFT_lod give it, taken as the diameter of the bounding sphere) becomes the value pi / 4 * h^2,
 *  which is the covered part of a square viewport; on a viewport of aspect a Ogre's value is that divided by a, so
 *  wider screens switch somewhat earlier. The LOD bias b of the cook profile scales h by 2^-b: a positive bias keeps
 *  the detail longer.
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
 *    "autoLodMinTriangles" (2000) gets a chain of generated levels (NaniteChain). The reduction is Ogre's
 *    MeshLodGenerator, which collapses edges by a quadric error cost; the levels only select triangles of the vertices of
 *    the mesh, so UV seams, skin weights and morph targets of the vertices that stay are exact. The cost of a collapse
 *    looks at positions only.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CLodCooker
{
    public:

    struct SLevel
    {
        Float32 screenRelativeHeight;
        CORE::CString manualMeshName;   /**< manual levels: the resource name of the mesh of the level */
        Float32 reduction;              /**< generated levels: the value of the reduction method */
        Float32 hysteresis;             /**< the screen relative height that the switch to this level is held back by on the way to a simpler level, 0 for none */

        SLevel( void );
    };
    typedef GUCEF::vector< SLevel > TLevelVector;

    /** The value of the screen ratio pixel count strategy for a screen relative height */
    static Float32 ToStrategyValue( Float32 screenRelativeHeight, Float32 lodBias );

    /** Gives the mesh the manual levels (after level 0, from near to far); the number of levels made */
    static UInt32 ApplyManualLevels( Ogre::MeshPtr& mesh, const TLevelVector& levels, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds one manual level behind the levels the mesh has (generated or manual), as its last level. Its strategy value must be
     *  smaller than that of the level before: 'lastLevelHeight' is the screen relative height of that level (0 when the mesh has no
     *  levels). False, reported, when it is not smaller or the level cannot be set. The mesh of the level is not loaded.
     */
    static bool AppendManualLevel( Ogre::MeshPtr& mesh, const SLevel& level, Float32 lastLevelHeight, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /** Generates the levels of the reduction table; the number of levels made */
    static UInt32 GenerateLevels( Ogre::MeshPtr& mesh, const CORE::CDataNode& lodSettings, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /** The levels (in the order of the mesh, nearest first) that the levels of detail of the mesh come from: the entries of 'levels' whose strategy value the mesh holds */
    static void SelectAppliedLevels( const Ogre::MeshPtr& mesh, const TLevelVector& levels, Float32 lodBias, TLevelVector& applied );

    /** The number of vertices and triangles of the mesh (level 0) */
    static void CountGeometry( const Ogre::MeshPtr& mesh, UInt32& vertices, UInt32& triangles );

    /** Generates the levels of a given table (the levels with a reduction); the number of levels made */
    static UInt32 GenerateLevels( Ogre::MeshPtr& mesh, const TLevelVector& levels, const CORE::CString& method, Float32 lodBias, ASSETCONVERTER::CConversionReport& report );

    /**
     *  The screen relative height of the level that the Unreal Engine computes when a static mesh has bAutoComputeLODScreenSize: the
     *  view distance at which the deviation shows as 'pixelError' pixels is d = maxDeviation * 960 / pixelError, and the height is the
     *  screen size of the bounding sphere (radius R) at the distance d + R of a 1920 x 1080 view with a horizontal field of view of 90
     *  degrees: 2 * max( 0.5 * P00, 0.5 * P11 ) * R / max( 1, d + R ) with P00 = 1 / tan( 45 degrees ) = 1 and P11 = P00 * 1920 / 1080.
     *  The result is held to 1 at most; a deviation of 0 gives 1. All lengths in the same unit, centimetres in the source.
     *  The constants (view distance 960 * maxDeviation / pixelError, the 90 degree horizontal field of view, the 1920 x 1080 projection with
     *  P11 = P00 * 1920 / 1080) are not checked against the engine source: the factor P11 decides between 0.808 (used here) and 0.4545 (P00 only)
     *  for a deviation of 1 cm, pixel error 8 and a radius of 100 cm.
     */
    static Float32 UnrealAutoScreenSize( Float32 maxDeviation, Float32 pixelError, Float32 sphereRadius );

    /**
     *  The screen relative height of an authored level that states none, computed as the source does: UnrealAutoScreenSize of the
     *  deviation of 'level' from 'first' (measured over the triangles of all sub meshes) and the bounding sphere of 'first'.
     *  @param unitsToCentimetres the number of centimetres in one unit of the meshes
     *  @return the height, 1 when the deviation cannot be measured
     */
    static Float32 AuthoredLevelHeight( const ASSETCONVERTER::CAssetMesh& first, const ASSETCONVERTER::CAssetMesh& level, Float32 pixelError, Float32 unitsToCentimetres );

    /**
     *  A chain of generated levels that each keep half the triangles of the level before, until a level has fewer than
     *  'minTriangles' triangles or there are 'maxLevels' levels (level 0 not counted); levels in the order of their lodIndex from 1.
     */
    static void NaniteChain( UInt32 triangleCount, Float32 pixelError, UInt32 minTriangles, UInt32 maxLevels, ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& chain );

    /**
     *  Generates the levels that a source generates itself. The mesh is level 0 (lodIndex 0). A level keeps the share of the
     *  triangles (criterion "triangles"), vertices ("vertices") or the larger of both shares ("any") of its base level that
     *  its settings give; the reduction is found by measuring the generated level. A level whose settings give no share (a
     *  maximum deviation only), whose base level is not made or that is no reduction is refused by name in the report. The
     *  height of a level is its stated height; when 'autoScreenSize' is set, or none is stated, it is UnrealAutoScreenSize of the
     *  measured deviation of the level from level 0 with the pixel error of the level.
     *  @param unitsToCentimetres the number of centimetres in one unit of the mesh
     *  @param levels receives the table of the levels that were made (the heights, the reductions that were applied)
     *  @return the number of levels of the mesh behind level 0
     */
    static UInt32 GenerateFromSettings( Ogre::MeshPtr& mesh, const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, bool autoScreenSize, Float32 unitsToCentimetres, Float32 lodBias, TLevelVector& levels, ASSETCONVERTER::CConversionReport& report );

    /** The number of vertices that the triangles of a level use and the number of triangles of the level (level 0 is the mesh itself) */
    static void CountLevel( const Ogre::MeshPtr& mesh, UInt32 lod, UInt32& vertices, UInt32& triangles );

    /** The reduction table of the "lod" rules, or the default table */
    static void ReadReductionTable( const CORE::CDataNode& lodSettings, TLevelVector& levels, CORE::CString& method );

    private:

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
