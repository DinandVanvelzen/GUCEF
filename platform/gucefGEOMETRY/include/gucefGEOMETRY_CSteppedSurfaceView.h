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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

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
 *  A read-only view over the memory of somebody else that holds a stepped surface: a grid of square cells in the XZ plane
 *  with four corner heights each. Two neighbouring cells whose shared corners have equal heights are one continuous
 *  ground; where the heights differ there is a step, which a height field with one height per vertex cannot express.
 *
 *  - Every attribute is an array of its own with a stride between cells and between rows, so the arrays can be members of
 *    a structure of the owner. Heights are UInt16 in steps of 'heightStep'; they need no alignment.
 *  - Corner order of a cell: ( x0, z0 ), ( x1, z0 ), ( x0, z1 ), ( x1, z1 ).
 *  - Cells have coordinates that count over the whole surface; a view shows the rectangle of them that starts at the first
 *    cell given to SetGrid. A cell outside of it reads as void (no ground).
 *  - A cell can hold a liquid (type not 0) with one height, and there can be a sparse second level of deck cells.
 *  - Far heights are an optional coarse array, one height per cell, over a larger area. They are used for the large-scale
 *    occlusion only.
 *  - The memory has to stay valid and unchanged while the view is used. Copying a view copies the pointers.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceView
{
    public:

    /** One cell of the second level; a structure because it is the memory layout of the array given to SetDecks */
    struct SDeckCell
    {
        Int32 cellX;
        Int32 cellZ;
        UInt16 cornerHeights[ 4 ];
    };

    CSteppedSurfaceView( void );

    /**
     *  Sets the rectangle of cells and drops all attributes.
     *  @param cellSize the side of a cell; use a multiple of 1/256 to get bit-equal borders of neighbouring meshes
     *  @return false for a size that is not positive
     */
    bool SetGrid( Int32 firstCellX, Int32 firstCellZ, UInt32 width, UInt32 depth, Float32 cellSize, Float32 heightStep );

    /** The four UInt16 corner heights of the first cell. Required */
    void SetCornerHeights( const void* first, UInt32 cellStride, UInt32 rowStride );

    /** One byte per cell whose meaning is up to the owner. Optional: 0 without it */
    void SetSurfaceTypes( const void* first, UInt32 cellStride, UInt32 rowStride );

    /** One byte per cell; a cell without ground has one of the bits of 'voidMask' set. Optional: all cells have ground without it */
    void SetFlags( const void* first, UInt32 cellStride, UInt32 rowStride, UInt8 voidMask );

    /** One type byte (0 for no liquid) and one UInt16 height per cell. Optional */
    void SetLiquids( const void* firstType, UInt32 typeCellStride, UInt32 typeRowStride, const void* firstHeight, UInt32 heightCellStride, UInt32 heightRowStride );

    /** One byte per cell, an angle code that is passed through to the liquid mesh. Optional: 0 without it */
    void SetLiquidDirections( const void* first, UInt32 cellStride, UInt32 rowStride );

    /** The cells of the second level that are of interest, in any order. Optional */
    void SetDecks( const SDeckCell* decks, UInt32 count );

    /** One UInt16 height per cell over a rectangle of its own. Optional, see the class description */
    void SetFarHeights( const void* first, UInt32 cellStride, UInt32 rowStride, Int32 firstCellX, Int32 firstCellZ, UInt32 width, UInt32 depth );

    /** True when a grid and the corner heights are set */
    bool IsValid( void ) const;

    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetFirstCellX( void ) const { return m_firstCellX; }
    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetFirstCellZ( void ) const { return m_firstCellZ; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetWidth( void ) const { return m_width; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetDepth( void ) const { return m_depth; }
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetCellSize( void ) const { return m_cellSize; }
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeightStep( void ) const { return m_heightStep; }
    GUCEF_GEOMETRY_FORCE_INLINE bool HasFarHeights( void ) const { return m_farHeights.IsSet(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetDeckCount( void ) const { return m_deckCount; }
    GUCEF_GEOMETRY_FORCE_INLINE const SDeckCell& GetDeck( UInt32 index ) const { return m_decks[ index ]; }

    GUCEF_GEOMETRY_FORCE_INLINE bool Contains( Int32 cellX, Int32 cellZ ) const
    {
        return cellX >= m_firstCellX && cellZ >= m_firstCellZ && cellX - m_firstCellX < (Int32) m_width && cellZ - m_firstCellZ < (Int32) m_depth;
    }

    /** True when the cell is in the view and has ground */
    GUCEF_GEOMETRY_FORCE_INLINE bool HasGround( Int32 cellX, Int32 cellZ ) const
    {
        return Contains( cellX, cellZ ) && 0 == ( ReadByte( m_flags, cellX, cellZ ) & m_voidMask );
    }

    /** The members below need a cell that is in the view */

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetCornerHeight( Int32 cellX, Int32 cellZ, UInt32 corner ) const
    {
        UInt16 height;
        memcpy( &height, m_cornerHeights.GetAddress( cellX - m_firstCellX, cellZ - m_firstCellZ ) + corner * sizeof( height ), sizeof( height ) );
        return (Float32) height * m_heightStep;
    }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetSurfaceType( Int32 cellX, Int32 cellZ ) const { return ReadByte( m_surfaceTypes, cellX, cellZ ); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetLiquidType( Int32 cellX, Int32 cellZ ) const { return ReadByte( m_liquidTypes, cellX, cellZ ); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetLiquidDirection( Int32 cellX, Int32 cellZ ) const { return ReadByte( m_liquidDirections, cellX, cellZ ); }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetLiquidHeight( Int32 cellX, Int32 cellZ ) const
    {
        return ReadHeight( m_liquidHeights, cellX - m_firstCellX, cellZ - m_firstCellZ );
    }

    /** The far height of a cell; false when there is none */
    GUCEF_GEOMETRY_FORCE_INLINE bool TryGetFarHeight( Int32 cellX, Int32 cellZ, Float32& height ) const
    {
        const Int32 x = cellX - m_farFirstCellX;
        const Int32 z = cellZ - m_farFirstCellZ;
        if ( !m_farHeights.IsSet() || x < 0 || z < 0 || x >= (Int32) m_farWidth || z >= (Int32) m_farDepth )
            return false;
        height = ReadHeight( m_farHeights, x, z );
        return true;
    }

    /** The bilinear height of the owner at ( u, v ), 0 to 1 within the cell */
    Float32 GetHeight( Int32 cellX, Int32 cellZ, Float32 u, Float32 v ) const;

    private:

    /** A strided array in the memory of the owner */
    class CPlane
    {
        public:

        CPlane( void )
            : m_first( GUCEF_NULL )
            , m_cellStride( 0 )
            , m_rowStride( 0 )
        {
        }

        GUCEF_GEOMETRY_FORCE_INLINE void Set( const void* first, UInt32 cellStride, UInt32 rowStride )
        {
            m_first = static_cast< const UInt8* >( first );
            m_cellStride = cellStride;
            m_rowStride = rowStride;
        }

        GUCEF_GEOMETRY_FORCE_INLINE bool IsSet( void ) const { return GUCEF_NULL != m_first; }

        GUCEF_GEOMETRY_FORCE_INLINE const UInt8* GetAddress( Int32 x, Int32 z ) const
        {
            return m_first + (size_t) z * m_rowStride + (size_t) x * m_cellStride;
        }

        private:

        const UInt8* m_first;
        UInt32 m_cellStride;
        UInt32 m_rowStride;
    };

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 ReadByte( const CPlane& plane, Int32 cellX, Int32 cellZ ) const
    {
        return plane.IsSet() ? *plane.GetAddress( cellX - m_firstCellX, cellZ - m_firstCellZ ) : (UInt8) 0;
    }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 ReadHeight( const CPlane& plane, Int32 x, Int32 z ) const
    {
        if ( !plane.IsSet() )
            return 0.0f;
        UInt16 height;
        memcpy( &height, plane.GetAddress( x, z ), sizeof( height ) );
        return (Float32) height * m_heightStep;
    }

    void ClearAttributes( void );

    CPlane m_cornerHeights;
    CPlane m_surfaceTypes;
    CPlane m_flags;
    CPlane m_liquidTypes;
    CPlane m_liquidHeights;
    CPlane m_liquidDirections;
    CPlane m_farHeights;
    const SDeckCell* m_decks;
    UInt32 m_deckCount;
    Int32 m_firstCellX;
    Int32 m_firstCellZ;
    UInt32 m_width;
    UInt32 m_depth;
    Int32 m_farFirstCellX;
    Int32 m_farFirstCellZ;
    UInt32 m_farWidth;
    UInt32 m_farDepth;
    Float32 m_cellSize;
    Float32 m_heightStep;
    UInt8 m_voidMask;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H ? */
