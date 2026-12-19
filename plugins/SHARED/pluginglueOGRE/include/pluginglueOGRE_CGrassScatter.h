/*
 *  pluginglueOGRE: Deterministic placement of the grass instances of one cell of a terrain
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H
#define GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#include "pluginglueOGRE_CFoliageDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#include "pluginglueOGRE_CInstanceBatchFile.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/**
 *  Places the instances of one variety of a grass type in one square cell of a terrain. Pure and deterministic: the same
 *  seed, variety and samplers give the same instances, on every platform, with no state between calls.
 *
 *  The cell is the square [cellMinX, cellMinX + cellSize) x [cellMinZ, cellMinZ + cellSize) in the local space of the terrain
 *  (metres, Y up). The expected count is densityPerSquareMetre x cellSize^2. With SType::useGrid the cell is divided in
 *  ceil( sqrt( expected ) )^2 grid cells, one candidate at the centre of each moved by (rand - 0.5) x placementJitter x grid
 *  cell size along both axes; without it the candidates are the 2D Halton sequence (bases 2 and 3) of the cell, offset by the
 *  seed, with floor( expected ) candidates and one more when a draw is below the fraction of expected. A candidate is kept
 *  when the weight at its place is above 0 and at least a draw in [0, 1) (thinning by weight; no weight sampler: weight 1),
 *  when the surface height is known there, the slope of the surface (degrees from the up axis) lies in
 *  [groundSlopeMin, groundSlopeMax] and the height of the surface lies in [heightMin, heightMax] when heightMax > heightMin.
 *  The placement rules (the grid rule, the jitter, the weight test) are those of the Unreal grass generator as ws23 2.1 records
 *  them; the constants of the engine source are not verified (V1).
 *
 *  The scale follows SType::scaling (uniform: one factor of scaleMin[ 0 ] .. scaleMax[ 0 ]; free: per axis; lock XY, XZ, YZ:
 *  the locked axes share one factor of the first of them). The rotation is a yaw about the up axis when randomYaw, after
 *  a tilt of the up axis towards the surface normal (alignToNormal, at most alignMaxAngle degrees when that is above 0) and a
 *  random tilt of at most randomPitchAngle degrees about a random horizontal axis. The offset along the up axis is a draw in
 *  [zOffsetMin, zOffsetMax] metres.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CGrassScatter
{
    public:

    /** The height of the surface at (x, z) and its unit normal; false when the surface is not defined there */
    typedef bool ( *THeightSampler )( void* user, Float32 x, Float32 z, Float32& height, Float32 normal[ 3 ] );

    /** The weight of the grass type at (x, z): 0 .. 1 */
    typedef Float32 ( *TWeightSampler )( void* user, Float32 x, Float32 z );

    /**
     *  Appends the instances of the cell to out.transforms (CInstanceBatchFile::FloatsPerInstance floats each: position,
     *  rotation x y z w, scale; the positions in the local space of the terrain). Returns the number appended.
     */
    static UInt32 ScatterCell( const CFoliageDefinition::SType& variety  ,
                               UInt32 seed                               ,
                               Float32 cellMinX                          ,
                               Float32 cellMinZ                          ,
                               Float32 cellSize                          ,
                               TWeightSampler weight                     ,
                               void* weightUser                          ,
                               THeightSampler height                     ,
                               void* heightUser                          ,
                               CInstanceBatchFile::SBatch& out           );

    /** The number of instances that the cell (i, j) of a count map holds */
    typedef Float32 ( *TCountSampler )( void* user, UInt32 cellI, UInt32 cellJ );

    /**
     *  The instances of a grass cell from a map of instance counts (a painted detail layer): the count map has countX by countZ cells
     *  of cellSizeX by cellSizeZ metres, its cell (0, 0) at the origin of the terrain; every cell holds counts( i, j ) instances at random
     *  positions in it. The grass cell takes the share of the count of a count cell that its overlap with it has (the fraction of the
     *  expected number is decided by a draw of the seed). 'mask' (may be NULL) returns above 0 where instances may grow, 0 for a hole.
     *  The appearance of an instance follows the variety as in ScatterCell(); the density, the grid and the jitter of the variety are not used.
     *  Returns the number appended.
     */
    static UInt32 ScatterCountCell( const CFoliageDefinition::SType& variety  ,
                                    UInt32 seed                               ,
                                    Float32 cellMinX                          ,
                                    Float32 cellMinZ                          ,
                                    Float32 cellSize                          ,
                                    Float32 countCellSizeX                    ,
                                    Float32 countCellSizeZ                    ,
                                    UInt32 countX                             ,
                                    UInt32 countZ                             ,
                                    TCountSampler counts                      ,
                                    void* countUser                           ,
                                    TWeightSampler mask                       ,
                                    void* maskUser                            ,
                                    THeightSampler height                     ,
                                    void* heightUser                          ,
                                    CInstanceBatchFile::SBatch& out           );

    /**
     *  The seed of a cell: FNV-1a (32 bit, offset basis 2166136261, prime 16777619) over the bytes of the terrain name, a 0
     *  byte, the grass type name, a 0 byte, then the four bytes (little endian) of the variety index, cellX and cellZ.
     */
    static UInt32 CellSeed( const CORE::CString& terrain, const CORE::CString& grassType, UInt32 variety, Int32 cellX, Int32 cellZ );

    private:

    CGrassScatter( void );      /**< only static members */
};

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLUGINGLUE_OGRE_CGRASSSCATTER_H ? */
