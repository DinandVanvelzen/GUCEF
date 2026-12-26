/*
 *  pluginglueOGRE: The arithmetic of drawing instance batches in spatial cells: cell sorting, instance matrices and visibility ranges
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parts of drawing an instance batch that need no render system: which spatial cell an instance belongs to, the 3x4
 *  world matrix rows that the instancing vertex shader reads, the bounds of a cell and when a cell is in its visible
 *  range. CInstanceBatchBuilder and CInstancedCellRenderable use these.
 *
 *  A 3x4 matrix is 12 Float32 in row major order: three rows of { x axis, y axis, z axis, translation } components.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CInstanceCellPartition
{
    public:

    /** A cell of the grid that divides the space in cubes of the cell size, the cube that holds the origin of the batch has the key 0,0,0 */
    class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SCellKey
    {
        public:

        Int32 x;
        Int32 y;
        Int32 z;

        SCellKey( void );
        SCellKey( Int32 kx, Int32 ky, Int32 kz );

        bool operator<( const SCellKey& other ) const;
        bool operator==( const SCellKey& other ) const;
    };

    typedef GUCEF::vector< UInt32 > TIndexVector;                   /**< indices of instances in a batch */
    typedef GUCEF::map< SCellKey, TIndexVector > TCellMap;

    /** The cell of a position relative to the origin of the batch; false for a cell size that is not above 0 */
    static bool GetCellKey( const Float32 position[ 3 ], Float32 cellSize, SCellKey& key );

    /** The centre of a cell, relative to the origin of the batch */
    static void GetCellCentre( const SCellKey& key, Float32 cellSize, Float32 centre[ 3 ] );

    /**
     *  Puts the instances of a batch in cells: for every cell that holds an instance the indices of those, in the order of the
     *  batch. Replaces the content of 'cells'. False for a cell size that is not above 0.
     */
    static bool SortIntoCells( const SFX::CInstanceBatchFile::SBatch& batch, Float32 cellSize, TCellMap& cells );

    /**
     *  The 3x4 matrix of an instance: its scale first, then its rotation (a unit quaternion x y z w), then its translation,
     *  the same matrix as Ogre::Matrix4::makeTransform() builds
     */
    static void MakeRows( const Float32 position[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ], Float32 rows[ 12 ] );

    /** The 3x4 matrix 'out' = 'a' applied after 'b' (a * b with both as 4x4 matrices with the bottom row 0 0 0 1); 'out' may be 'a' or 'b' */
    static void MultiplyRows( const Float32 a[ 12 ], const Float32 b[ 12 ], Float32 out[ 12 ] );

    /**
     *  The box around the instances of one cell in the space of the cell centre: the positions of the instances grown on every
     *  side by the radius of the mesh (counted from its origin) times the largest scale of the instance. 'rowsOfMesh' is the
     *  matrix that places the mesh in the space of the instance (the transform of the entity in the cooked scene); its scale
     *  and offset are part of the grown amount. A cell without instances gives an empty box (min above max).
     */
    static void ComputeCellBounds( const SFX::CInstanceBatchFile::SBatch& batch, const TIndexVector& instances, const Float32 centre[ 3 ],
                                   Float32 meshRadius, const Float32 rowsOfMesh[ 12 ], Float32 boundsMin[ 3 ], Float32 boundsMax[ 3 ] );

    /**
     *  Whether a cell is in the visible range of the batch: 'distance' is that from the camera to the centre of the cell and
     *  'radius' that of the cell. Visible when part of the cell can be beyond 'visibleFrom' and part of it within 'visibleTo'
     *  (0 for either: no limit).
     */
    static bool IsInVisibleRange( Float32 distance, Float32 radius, Float32 visibleFrom, Float32 visibleTo );

    /** The level of detail to draw when 'wanted' is asked for and 'available' levels exist (0 is the most detailed) */
    static UInt32 ClampLodIndex( UInt32 wanted, UInt32 available );

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< TIndexVector > TIndexVectorVector;

    /**
     *  The value of the screen ratio level of detail strategy of Ogre (ScreenRatioPixelCountLodStrategy) for a sphere of
     *  'radius' at the squared distance 'distanceSquared' from a perspective camera with the projection matrix elements
     *  P[0][0] = 'p00' and P[1][1] = 'p11': 0.25 pi r r p00 p11 / d d, the part of the screen the sphere covers. The
     *  largest Float32 for a distance of 0.
     */
    static Float32 ComputeScreenRatio( Float32 radius, Float32 distanceSquared, Float32 p00, Float32 p11 );

    /**
     *  The level of detail for a value of a descending strategy (larger is more detailed): the largest i with 'value' <=
     *  lodValues[ i ], as Ogre's Mesh::getLodIndex() for such strategies; 'lodValues' holds the value of every level from
     *  level 0, descending. 0 when there are no values or the value is above every one.
     */
    static UInt32 SelectLod( Float32 value, const TFloatVector& lodValues );

    /**
     *  Sorts instances by their level of detail. 'rows' has the 3x4 world matrix of each instance (12 Float32 per instance);
     *  the value of an instance is ComputeScreenRatio() of 'radius' times its largest scale (the longest of the three first
     *  columns of the matrix) at the distance from 'cameraPos' to its translation. 'lodValues' as SelectLod() takes them
     *  (lodValues[ 0 ] for level 0, usually the largest Float32). 'bins' gets one list per level, with the instance indices
     *  of that level in ascending order. 'ditherBand' (a fraction, 0: none) widens every level upwards: an instance with
     *  lodValues[ l + 1 ] < value <= lodValues[ l + 1 ] * ( 1 + ditherBand ) is in the list of level l (its level) and of
     *  level l + 1, and 'fades' (one per instance) gets its crossfade ( value - lodValues[ l + 1 ] ) / ( lodValues[ l + 1 ] *
     *  ditherBand ), 1 for an instance outside a band. 'distanceTolerance' (metres) puts an instance in every level that a
     *  camera within that distance of 'cameraPos' could give it, so lists made at one camera position hold every
     *  instance a level needs while the camera stays within the tolerance.
     */
    static void BinByLod( const Float32* rows, UInt32 count, const Float32 cameraPos[ 3 ], Float32 radius, Float32 p00, Float32 p11,
                          const TFloatVector& lodValues, Float32 ditherBand, TIndexVectorVector& bins, TFloatVector& fades,
                          Float32 distanceTolerance = 0.0f );

    /** The largest scale of a 3x4 matrix: the length of the longest of its first three columns */
    static Float32 GetLargestScale( const Float32 rows[ 12 ] );
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */
