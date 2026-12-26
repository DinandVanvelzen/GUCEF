/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

#ifndef GUCEF_MATH_COPENSIMPLEX2NOISE_H
#include "gucefMATH_COpenSimplex2Noise.h"
#define GUCEF_MATH_COPENSIMPLEX2NOISE_H
#endif /* GUCEF_MATH_COPENSIMPLEX2NOISE_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#include "gucefGEOMETRY_CSteppedSurfaceView.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H
#include "gucefGEOMETRY_CSteppedSurfaceCell.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELL_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H
#include "gucefGEOMETRY_CSteppedSurfaceCellIndex.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H
#include "gucefGEOMETRY_CSteppedSurfaceSample.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESAMPLE_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#include "gucefGEOMETRY_CSteppedSurfaceSettings.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The smooth ground of one chunk of a stepped surface as a function per cell: a bicubic patch through the corner heights
 *  whose slopes use only cells that are connected, kept within a limit of the bilinear height, plus relief. Used by
 *  CSteppedSurfaceMesher.
 *
 *  - Holds a copy of the cells of the chunk and a border of BorderCells around it. Cell indices are relative to the first
 *    cell of the chunk and run from -BorderCells.
 *  - Lattice points have the same indices as the cell that starts there. The quadrants around a point are the cells
 *    0: ( -x, -z ), 1: ( +x, -z ), 2: ( -x, +z ), 3: ( +x, +z ).
 *  - Two shapes that overlap give bit-equal results at the same place.
 *  - The arrays are kept between calls, so a second use for chunks of the same size does not allocate.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceShape
{
    public:

    enum { BorderCells = 3 };
    enum { FineSteps = 4 };        /**< steps of the fine lattice per cell */
    enum { NoGroup = 255 };

    CSteppedSurfaceShape( void );

    /** Copies 'cells' x 'cells' cells and the border; Prepare has to follow */
    void Load( const CSteppedSurfaceView& view, Int32 firstCellX, Int32 firstCellZ, UInt32 cells );

    /** Between Load and Prepare of both: a cell that has ground in only one of the two gets it in the other, 'depth' lower */
    static void FillVoids( CSteppedSurfaceShape& a, CSteppedSurfaceShape& b, Float32 depth );

    /** Finds what is connected, the slopes and the relief */
    void Prepare( const CSteppedSurfaceSettings& settings );

    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceCell& GetCell( Int32 i, Int32 j ) const { return m_cells[ Index( i, j ) ]; }

    /** True when the cells ( i - 1, j ) and ( i, j ) both have ground that is continuous between them */
    GUCEF_GEOMETRY_FORCE_INLINE bool IsConnectedX( Int32 i, Int32 j ) const { return 0 != m_connectedX[ Index( i, j ) ]; }

    /** True when the cells ( i, j - 1 ) and ( i, j ) both have ground that is continuous between them */
    GUCEF_GEOMETRY_FORCE_INLINE bool IsConnectedZ( Int32 i, Int32 j ) const { return 0 != m_connectedZ[ Index( i, j ) ]; }

    /**
     *  For the four quadrants of a lattice point the lowest quadrant that is connected to it around the point, NoGroup for
     *  a cell without ground.
     */
    GUCEF_GEOMETRY_FORCE_INLINE const UInt8* GetGroups( Int32 i, Int32 j ) const { return &m_groups[ 4 * Index( i, j ) ]; }

    /**
     *  The ground of the nearest of the given cells at the fine lattice point ( fineX, fineZ ) moved by ( moveX, moveZ )
     *  cells. Outside of a cell its function is continued. When several cells are equally near the result is their mean, or
     *  the first of them with 'firstOnly'.
     */
    void Sample( const CSteppedSurfaceCellIndex* cells, UInt32 cellCount, Int32 fineX, Int32 fineZ, Float32 moveX, Float32 moveZ, bool firstOnly, CSteppedSurfaceSample& out ) const;

    private:

    GUCEF_GEOMETRY_FORCE_INLINE size_t Index( Int32 i, Int32 j ) const
    {
        return (size_t) ( j + BorderCells ) * m_width + (size_t) ( i + BorderCells );
    }

    void SampleCell( const CSteppedSurfaceCell& cell, Float32 u, Float32 v, CSteppedSurfaceSample& out ) const;

    void AddRelief( Float32 fineX, Float32 fineZ, CSteppedSurfaceSample& sample ) const;

    void PrepareConnections( void );

    void PrepareSlopes( void );

    void PrepareRelief( const CSteppedSurfaceSettings& settings );

    GUCEF::vector< CSteppedSurfaceCell > m_cells;
    GUCEF::vector< UInt8 > m_connectedX;
    GUCEF::vector< UInt8 > m_connectedZ;
    GUCEF::vector< UInt8 > m_groups;
    GUCEF::vector< Float32 > m_reliefScale;     /**< per lattice point of the cells */
    GUCEF::vector< Float32 > m_relief;          /**< per fine lattice point of the chunk and one cell around it */
    MATH::COpenSimplex2Noise m_noise;
    Int32 m_firstCellX;
    Int32 m_firstCellZ;
    UInt32 m_cellCount;                         /**< of the chunk, along one side */
    UInt32 m_width;                             /**< with the border */
    UInt32 m_reliefWidth;
    Float32 m_cellSize;
    Float32 m_smoothingLimit;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H ? */
