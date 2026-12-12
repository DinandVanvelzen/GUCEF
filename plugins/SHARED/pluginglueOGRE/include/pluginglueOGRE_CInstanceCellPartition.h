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

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#include "pluginglueOGRE_CInstanceBatchFile.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCEBATCHFILE_H ? */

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
    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SCellKey
    {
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
    static bool SortIntoCells( const CInstanceBatchFile::SBatch& batch, Float32 cellSize, TCellMap& cells );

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
    static void ComputeCellBounds( const CInstanceBatchFile::SBatch& batch, const TIndexVector& instances, const Float32 centre[ 3 ],
                                   Float32 meshRadius, const Float32 rowsOfMesh[ 12 ], Float32 boundsMin[ 3 ], Float32 boundsMax[ 3 ] );

    /**
     *  Whether a cell is in the visible range of the batch: 'distance' is that from the camera to the centre of the cell and
     *  'radius' that of the cell. Visible when part of the cell can be beyond 'visibleFrom' and part of it within 'visibleTo'
     *  (0 for either: no limit).
     */
    static bool IsInVisibleRange( Float32 distance, Float32 radius, Float32 visibleFrom, Float32 visibleTo );

    /** The level of detail to draw when 'wanted' is asked for and 'available' levels exist (0 is the most detailed) */
    static UInt32 ClampLodIndex( UInt32 wanted, UInt32 available );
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
