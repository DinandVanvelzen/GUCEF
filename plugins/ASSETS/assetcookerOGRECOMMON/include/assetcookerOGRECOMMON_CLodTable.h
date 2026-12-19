/*
 *  assetcookerOGRECOMMON: the levels of detail of cooked meshes: their switch values and the tables they come from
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H
#include "assetcookerOGRECOMMON_CLodLevel.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODLEVEL_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The levels of detail of the cooked meshes, with the screen ratio pixel count strategy of the engines
 *  ("screen_ratio_pixel_count"): the value of a level is the part of the viewport that the bounding sphere of the
 *  object covers when it switches to that level.
 *
 *  A screen relative height h (the height of the object relative to the height of the screen, as LOD groups and the
 *  screen coverage of MSFT_lod give it, taken as the diameter of the bounding sphere) becomes the value pi / 4 * h^2,
 *  which is the covered part of a square viewport; on a viewport of aspect a the value of the engine is that divided by
 *  a, so wider screens switch somewhat earlier. The LOD bias b of the cook profile scales h by 2^-b: a positive bias
 *  keeps the detail longer.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodTable
{
    public:

    typedef GUCEF::vector< CLodLevel > TLevelVector;
    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The value of the screen ratio pixel count strategy for a screen relative height */
    static Float32 ToStrategyValue( Float32 screenRelativeHeight, Float32 lodBias );

    /** Orders the levels from near to far: the largest height first, equal heights in their order */
    static void SortByHeight( TLevelVector& levels );

    /** The reduction table of the "lod" rules, or the default table */
    static void ReadReductionTable( const CORE::CDataNode& lodSettings, TLevelVector& levels, CORE::CString& method );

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
     *  Finds the expected value that each level of a mesh was made with: a generator leaves out levels that reduce nothing.
     *  Every value takes the nearest expected value, relative to its size, that no value before it took.
     *  @param values the strategy values of the levels of the mesh, from level 1
     *  @param expected the strategy values that were asked for
     *  @param matches receives per value the index in 'expected', or the size of 'expected' when none is left
     */
    static void MatchValues( const TFloatVector& values, const TFloatVector& expected, TUInt32Vector& matches );

    /** The levels (from near to far) that the levels of a mesh come from: the entries of 'levels' whose strategy value the mesh holds */
    static void SelectLevels( const TLevelVector& levels, const TFloatVector& values, Float32 lodBias, TLevelVector& selected );

    private:

    CLodTable( void );
    ~CLodTable();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODTABLE_H ? */
