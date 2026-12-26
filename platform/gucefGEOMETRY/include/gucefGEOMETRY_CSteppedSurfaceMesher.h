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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H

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

#ifndef GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#include "gucefGEOMETRY_CCellDistanceField.h"
#define GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#endif /* GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#include "gucefGEOMETRY_CSteppedSurfaceSettings.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESETTINGS_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#include "gucefGEOMETRY_CSteppedSurfaceView.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H
#include "gucefGEOMETRY_CSteppedSurfaceShape.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACESHAPE_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#include "gucefGEOMETRY_CSteppedSurfaceMesh.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H ? */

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
 *  Turns the cells of a stepped surface into smooth ground, sculpted walls, liquid sheets and decks, one square chunk of
 *  cells at a time.
 *
 *  How it works: the ground is a regular grid of squares of a quarter cell whose vertices are moved sideways. The edges
 *  between cells that are not continuous form lines; the lines are smoothed and get some noise, and the movement fades
 *  out within half a cell. A vertex on such an edge exists once per side, at the same place with different heights, and a
 *  wall joins the two.
 *
 *  What holds for every surface and all settings, with 'half' for half a cell:
 *  - The ground has no folded and no missing triangles at any level.
 *  - A drawn edge is at most 0.35 half away from the edge of the cells, and at most 0.665 half (0.47 along each axis)
 *    where the line turns. It is the same line at every level.
 *  - A ground vertex is at most the smoothing limit plus the relief height above or below the bilinear height of its cell.
 *  - A wall does not lean out of its drawn edge below the clear height above the lower ground, and at most 0.5 half above.
 *  - Ground and walls meet in shared positions, and the walls of one edge end on both grounds.
 *  - Meshes of neighbouring chunks have bit-equal positions and normals on their common border, when the cell size is a
 *    multiple of 1/256, their settings are equal and each view contains the chunk and CSteppedSurfaceShape::BorderCells
 *    cells around it (cells outside of the surface may be missing). The coordinates of the surface stay below 2048.
 *  - A wall belongs to the chunk of the higher cell.
 *
 *  Working memory is kept, so once the mesher and the output mesh have seen a chunk of the same kind nothing is allocated.
 *  An object is used by one thread at a time; it has no shared state, so every task has a mesher of its own.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceMesher
{
    public:

    enum { MaxCellCount = 128 };    /**< cells along one side of a chunk */

    CSteppedSurfaceMesher( void );

    void SetSettings( const CSteppedSurfaceSettings& settings );

    const CSteppedSurfaceSettings& GetSettings( void ) const;

    /**
     *  Makes the meshes of the chunk of 'cellCount' x 'cellCount' cells that starts at the given cell.
     *  @return false, with 'out' unchanged, for a view that is not valid or a cell count out of range
     */
    bool Build( const CSteppedSurfaceView& view, Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, CSteppedSurfaceMesh& out );

    /**
     *  As Build for the cells of 'after', and gives every vertex of ground and walls its height on the surface of
     *  'before'. Moving all heights from the old to the new ones together keeps the surface closed. Cells that have ground
     *  in only one of the two are the depth setting of voids lower in the other. A vertex whose surroundings are the same
     *  in both has equal heights.
     *  @return false, with 'out' unchanged, also when the cell sizes of the views differ
     */
    bool BuildTransition( const CSteppedSurfaceView& before, const CSteppedSurfaceView& after, Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, CSteppedSurfaceMesh& out );

    private:

    /** The ground at one lattice point as seen from one side */
    class CNode
    {
        public:

        CNode( void )
            : m_height( 0.0f )
            , m_oldHeight( 0.0f )
        {
            for ( UInt32 n=0; n<3; ++n )
                m_normal[ n ] = 0.0f;
        }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeight( void ) const { return m_height; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetHeight( Float32 value ) { m_height = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOldHeight( void ) const { return m_oldHeight; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOldHeight( Float32 value ) { m_oldHeight = value; }

        GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetNormal( void ) const { return m_normal; }

        GUCEF_GEOMETRY_FORCE_INLINE void SetNormal( const Float32* normal )
        {
            for ( UInt32 n=0; n<3; ++n )
                m_normal[ n ] = normal[ n ];
        }

        private:

        Float32 m_height;
        Float32 m_oldHeight;
        Float32 m_normal[ 3 ];
    };

    /** A point of an edge line that can move, with its two neighbours along the line */
    class CLinePoint
    {
        public:

        CLinePoint( void )
            : m_x( 0 )
            , m_z( 0 )
            , m_index( 0 )
            , m_isTurn( false )
            , m_isMiddle( false )
        {
            for ( UInt32 n=0; n<2; ++n )
            {
                m_neighbour[ n ] = 0;
                m_offsetX[ n ] = 0.0f;
                m_offsetZ[ n ] = 0.0f;
            }
        }

        GUCEF_GEOMETRY_FORCE_INLINE Int32 GetX( void ) const { return m_x; }    /**< half lattice */
        GUCEF_GEOMETRY_FORCE_INLINE void SetX( Int32 value ) { m_x = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Int32 GetZ( void ) const { return m_z; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetZ( Int32 value ) { m_z = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetIndex( void ) const { return m_index; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetIndex( UInt32 value ) { m_index = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetNeighbour( UInt32 index ) const { return m_neighbour[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetNeighbour( UInt32 index, UInt32 value ) { m_neighbour[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOffsetX( UInt32 index ) const { return m_offsetX[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOffsetX( UInt32 index, Float32 value ) { m_offsetX[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOffsetZ( UInt32 index ) const { return m_offsetZ[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOffsetZ( UInt32 index, Float32 value ) { m_offsetZ[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE bool IsTurn( void ) const { return m_isTurn; }    /**< the line changes direction here */
        GUCEF_GEOMETRY_FORCE_INLINE void SetIsTurn( bool value ) { m_isTurn = value; }

        GUCEF_GEOMETRY_FORCE_INLINE bool IsMiddle( void ) const { return m_isMiddle; }    /**< the middle of a cell edge, not a corner */
        GUCEF_GEOMETRY_FORCE_INLINE void SetIsMiddle( bool value ) { m_isMiddle = value; }

        private:

        Int32 m_x;
        Int32 m_z;
        UInt32 m_index;
        UInt32 m_neighbour[ 2 ];
        Float32 m_offsetX[ 2 ];
        Float32 m_offsetZ[ 2 ];
        bool m_isTurn;
        bool m_isMiddle;
    };

    /** The place of one column of wall vertices, seen from the cell that owns the wall. Of two values [ 0 ] is of the owner and [ 1 ] of the other cell */
    class CColumn
    {
        public:

        CColumn( void )
            : m_x( 0.0f )
            , m_z( 0.0f )
            , m_outX( 0.0f )
            , m_outZ( 0.0f )
            , m_amplitude( 0.0f )
            , m_variation( 0.0f )
            , m_firstVertex( 0 )
            , m_rows( 0 )
            , m_emittedSide( 2 )
            , m_isVoid( false )
        {
            for ( UInt32 n=0; n<2; ++n )
            {
                m_height[ n ] = 0.0f;
                m_oldHeight[ n ] = 0.0f;
                m_occlusion[ n ] = 0.0f;
                m_lowest[ n ] = 0.0f;
                m_highest[ n ] = 0.0f;
                m_liquid[ n ] = 0.0f;
            }
        }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetX( void ) const { return m_x; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetX( Float32 value ) { m_x = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetZ( void ) const { return m_z; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetZ( Float32 value ) { m_z = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOutX( void ) const { return m_outX; }    /**< towards the other cell */
        GUCEF_GEOMETRY_FORCE_INLINE void SetOutX( Float32 value ) { m_outX = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOutZ( void ) const { return m_outZ; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOutZ( Float32 value ) { m_outZ = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetAmplitude( void ) const { return m_amplitude; }    /**< 0 to 1, how much of the sideways shape applies */
        GUCEF_GEOMETRY_FORCE_INLINE void SetAmplitude( Float32 value ) { m_amplitude = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeight( UInt32 index ) const { return m_height[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetHeight( UInt32 index, Float32 value ) { m_height[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOldHeight( UInt32 index ) const { return m_oldHeight[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOldHeight( UInt32 index, Float32 value ) { m_oldHeight[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOcclusion( UInt32 index ) const { return m_occlusion[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetOcclusion( UInt32 index, Float32 value ) { m_occlusion[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetVariation( void ) const { return m_variation; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetVariation( Float32 value ) { m_variation = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLowest( UInt32 index ) const { return m_lowest[ index ]; }    /**< lowest corner of the cells of that side */
        GUCEF_GEOMETRY_FORCE_INLINE void SetLowest( UInt32 index, Float32 value ) { m_lowest[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHighest( UInt32 index ) const { return m_highest[ index ]; }    /**< highest corner of the cells of that side */
        GUCEF_GEOMETRY_FORCE_INLINE void SetHighest( UInt32 index, Float32 value ) { m_highest[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLiquid( UInt32 index ) const { return m_liquid[ index ]; }    /**< highest liquid of that side */
        GUCEF_GEOMETRY_FORCE_INLINE void SetLiquid( UInt32 index, Float32 value ) { m_liquid[ index ] = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetFirstVertex( void ) const { return m_firstVertex; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetFirstVertex( UInt32 value ) { m_firstVertex = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetRows( void ) const { return m_rows; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetRows( UInt32 value ) { m_rows = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetEmittedSide( void ) const { return m_emittedSide; }    /**< the high side it was emitted for, 2 for not emitted */
        GUCEF_GEOMETRY_FORCE_INLINE void SetEmittedSide( UInt32 value ) { m_emittedSide = value; }

        GUCEF_GEOMETRY_FORCE_INLINE bool IsVoid( void ) const { return m_isVoid; }    /**< the other cell has no ground */
        GUCEF_GEOMETRY_FORCE_INLINE void SetIsVoid( bool value ) { m_isVoid = value; }

        private:

        Float32 m_x;
        Float32 m_z;
        Float32 m_outX;
        Float32 m_outZ;
        Float32 m_amplitude;
        Float32 m_height[ 2 ];
        Float32 m_oldHeight[ 2 ];
        Float32 m_occlusion[ 2 ];
        Float32 m_variation;
        Float32 m_lowest[ 2 ];
        Float32 m_highest[ 2 ];
        Float32 m_liquid[ 2 ];
        UInt32 m_firstVertex;
        UInt32 m_rows;
        UInt32 m_emittedSide;
        bool m_isVoid;
    };

    /** Bottom vertices of two wall columns, for the foot */
    class CFoot
    {
        public:

        CFoot( void )
        {
            for ( UInt32 n=0; n<2; ++n )
                m_vertex[ n ] = 0;
        }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetVertex( UInt32 index ) const { return m_vertex[ index ]; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetVertex( UInt32 index, UInt32 value ) { m_vertex[ index ] = value; }

        private:

        UInt32 m_vertex[ 2 ];
    };

    /** A wall column on the border of the chunk */
    class CBorderColumn
    {
        public:

        CBorderColumn( void )
            : m_firstVertex( 0 )
            , m_rows( 0 )
            , m_inX( 0.0f )
            , m_inZ( 0.0f )
        {
        }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetFirstVertex( void ) const { return m_firstVertex; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetFirstVertex( UInt32 value ) { m_firstVertex = value; }

        GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetRows( void ) const { return m_rows; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetRows( UInt32 value ) { m_rows = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetInX( void ) const { return m_inX; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetInX( Float32 value ) { m_inX = value; }

        GUCEF_GEOMETRY_FORCE_INLINE Float32 GetInZ( void ) const { return m_inZ; }
        GUCEF_GEOMETRY_FORCE_INLINE void SetInZ( Float32 value ) { m_inZ = value; }

        private:

        UInt32 m_firstVertex;
        UInt32 m_rows;
        Float32 m_inX;
        Float32 m_inZ;
    };

    void Generate( const CSteppedSurfaceView& view, CSteppedSurfaceMesh& out );
    void FindLines( void );
    void SmoothLines( void );
    void PlacePoints( void );
    void ComputeNodes( void );
    void ComputeCornerNodes( Int32 i, Int32 j );
    void ComputeEdgeNodes( const CSteppedSurfaceCellIndex& first, const CSteppedSurfaceCellIndex& second, bool alongX, CNode* nodes );
    void ComputeOcclusion( const CSteppedSurfaceView& view );
    void SampleNode( const CSteppedSurfaceCellIndex* cells, UInt32 cellCount, Int32 fineX, Int32 fineZ, CSteppedSurfaceSample& sample, Float32& change ) const;
    void FinishNode( const CSteppedSurfaceSample& own, Float32 change, bool hasStep, Float32 step, bool dry, Float32 outX, Float32 outZ, Int32 fineX, Int32 fineZ, CNode& node ) const;

    void EmitGround( UInt32 level, CSteppedSurfaceMesh& out );
    void EmitGroundSkirts( UInt32 level, CSteppedSurfaceMeshPart& part );
    void EmitQuad( CSteppedSurfaceMeshPart& part, UInt32 v00, UInt32 v10, UInt32 v01, UInt32 v11 ) const;
    void EmitGroundCell( UInt32 level, Int32 i, Int32 j, CSteppedSurfaceMeshPart& part );
    UInt32 GetGroundVertex( CSteppedSurfaceMeshPart& part, Int32 i, Int32 j, UInt32 a, UInt32 b );

    void EmitWalls( UInt32 level, CSteppedSurfaceMesh& out );
    void EmitEdgeWall( UInt32 level, Int32 i, Int32 j, UInt32 side, CSteppedSurfaceMeshPart& part );
    void MakeColumn( Int32 i, Int32 j, UInt32 side, UInt32 step, CColumn& column ) const;
    void EmitColumn( UInt32 level, UInt32 highSide, CColumn& column, CSteppedSurfaceMeshPart& part ) const;
    void EmitStrip( const CColumn& from, const CColumn& to, bool forward, CSteppedSurfaceMeshPart& part ) const;
    void EmitHiddenWalls( CSteppedSurfaceMeshPart& part ) const;
    Float32 GetWallShape( Float32 worldX, Float32 worldZ, Float32 y, Float32 low, Float32 high, Float32 recedeBelow, Float32 recedeAbove, Float32 leanAbove ) const;

    void EmitLiquids( CSteppedSurfaceMesh& out );
    void EmitLiquidCell( Int32 i, Int32 j, CSteppedSurfaceMeshPart& part ) const;
    bool IsLiquidJoined( Int32 i, Int32 j, Int32 otherI, Int32 otherJ ) const;
    Float32 GetLiquidHeight( Int32 i, Int32 j, UInt32 a, UInt32 b ) const;

    void EmitDecks( const CSteppedSurfaceView& view, CSteppedSurfaceMesh& out );
    void EmitDeckBox( const Float32* corners, UInt32 sides, UInt8 mark, CSteppedSurfaceMeshPart& part ) const;

    void SetVertexValues( Int32 i, Int32 j, UInt32 a, UInt32 b, UInt8* values ) const;
    void UpdateCellBoxes( CSteppedSurfaceMesh& out ) const;

    bool IsLine( Int32 i, Int32 j, Int32 otherI, Int32 otherJ, bool connected ) const;
    /** The direction across the line at a fine lattice point of the chunk, on the side of ( towardsX, towardsZ ) */
    void GetLineNormal( Int32 fineX, Int32 fineZ, Float32 towardsX, Float32 towardsZ, Float32& x, Float32& z, Float32& amplitude ) const;

    GUCEF_GEOMETRY_FORCE_INLINE size_t HalfIndex( Int32 x, Int32 z ) const
    {
        return (size_t) ( z + 2 * CSteppedSurfaceShape::BorderCells ) * m_halfWidth + (size_t) ( x + 2 * CSteppedSurfaceShape::BorderCells );
    }

    GUCEF_GEOMETRY_FORCE_INLINE size_t FineIndex( Int32 x, Int32 z ) const { return (size_t) z * m_fineWidth + (size_t) x; }

    GUCEF_GEOMETRY_FORCE_INLINE size_t CornerIndex( Int32 i, Int32 j ) const { return 4 * ( (size_t) j * ( m_cells + 1 ) + (size_t) i ); }

    /** Where the node ( a, b ) of a cell is stored, a and b from 0 to 4 */
    size_t GetNodeIndex( Int32 i, Int32 j, UInt32 a, UInt32 b ) const;

    CSteppedSurfaceMesher( const CSteppedSurfaceMesher& src );              /**< not implemented: working memory is not to be copied */
    CSteppedSurfaceMesher& operator=( const CSteppedSurfaceMesher& src );   /**< not implemented */

    CSteppedSurfaceSettings m_settings;
    CSteppedSurfaceShape m_shape;
    CSteppedSurfaceShape m_oldShape;
    CCellDistanceField m_distance;
    MATH::COpenSimplex2Noise m_edgeNoiseX;
    MATH::COpenSimplex2Noise m_edgeNoiseZ;
    MATH::COpenSimplex2Noise m_detailNoise;

    GUCEF::vector< UInt8 > m_lineMarks;             /**< per half lattice point with the border: on an edge line */
    GUCEF::vector< Float32 > m_moveX;               /**< per half lattice point with the border, in half cells */
    GUCEF::vector< Float32 > m_moveZ;
    GUCEF::vector< Float32 > m_lineNormalX;         /**< 0 at a point that cannot move */
    GUCEF::vector< Float32 > m_lineNormalZ;
    GUCEF::vector< CLinePoint > m_linePoints;
    GUCEF::vector< Float32 > m_newMoves;            /**< two per line point */
    GUCEF::vector< Float32 > m_fineMoveX;           /**< per fine lattice point of the chunk, in cells */
    GUCEF::vector< Float32 > m_fineMoveZ;
    GUCEF::vector< Float32 > m_occlusion;           /**< per corner and quadrant */
    GUCEF::vector< Float32 > m_variation;           /**< per corner */
    GUCEF::vector< CNode > m_nodes;                 /**< corners, then edges, then the inside of the cells */
    GUCEF::vector< UInt32 > m_vertexOfNode;
    GUCEF::vector< CFoot > m_feet;
    GUCEF::vector< CBorderColumn > m_borderColumns;

    size_t m_firstEdgeXNode;
    size_t m_firstEdgeZNode;
    size_t m_firstInnerNode;
    Int32 m_firstCellX;
    Int32 m_firstCellZ;
    Int32 m_cells;
    UInt32 m_halfWidth;
    UInt32 m_fineWidth;
    Float32 m_cellSize;
    Float32 m_half;
    bool m_transition;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHER_H ? */
